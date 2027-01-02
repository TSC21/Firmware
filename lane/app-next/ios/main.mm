/**
 * @file main.mm
 *
 * The simulator as an iOS app: the picture of the flight and what PX4 says about it. PX4 runs inside of this app, and UIKit
 * button presses go to its simulation thread.
 */
#import <QuartzCore/QuartzCore.h>
#import <UIKit/UIKit.h>

#include "../cpp/flight.hpp"
#include "../cpp/scene.hpp"
#include "gl_on_metal.hpp"

#include <algorithm>
#include <cstdio>
#include <memory>
#include <string>

static UIColor *colour(uint32_t rgb) { return [UIColor colorWithRed:(rgb >> 16) / 255. green:(rgb >> 8 & 255) / 255. blue:(rgb & 255) / 255. alpha:1.]; }

/** For whoever records this: a line with the real time */
static void note(NSString *text)
{
	NSString *const path = [NSHomeDirectory() stringByAppendingPathComponent:@"Documents/log.txt"];
	static FILE *const file = fopen(path.UTF8String, "w");

	if (file) { fprintf(file, "%.3f %s\n", [NSDate date].timeIntervalSince1970, text.UTF8String); fflush(file); }
}

@interface SceneView : UIView
@end

@implementation SceneView {
	std::unique_ptr<gl::Canvas> _canvas;
	std::unique_ptr<Scene> _scene;
	CFTimeInterval _before;
	std::array<float, 2> _target;
	BOOL _hasTarget;
}

+ (Class)layerClass { return [CAMetalLayer class]; }

- (void)layoutSubviews
{
	[super layoutSubviews];

	if (_canvas || self.bounds.size.width < self.bounds.size.height) { return; }

	CAMetalLayer *const layer = (CAMetalLayer *)self.layer;
	const int width = 1174, height = static_cast<int>(width * self.bounds.size.height / self.bounds.size.width); // as wide as the phone with Android
	layer.device = MTLCreateSystemDefaultDevice();
	layer.pixelFormat = gl::COLOUR;
	layer.opaque = YES;
	layer.drawableSize = CGSizeMake(width, height);
	_canvas.reset(new gl::Canvas{layer.device, width, height});
	_scene.reset(new Scene);
	_scene->resize(width, height);
	note([NSString stringWithFormat:@"%@, %d x %d, good shaders: %d", layer.device.name, width, height, gl::programs.back().solid != nil]);
}

- (void)draw:(const Flight::State &)state
{
	if (!_scene) { return; }

	const CFTimeInterval now = CACurrentMediaTime();

	if (state.has_target && (!_hasTarget || state.target_ned_m != _target)) { _scene->show_target(state.target_ned_m[0], state.target_ned_m[1]); }

	if (!state.has_target && _hasTarget) { _scene->hide_target(); }

	_target = state.target_ned_m;
	_hasTarget = state.has_target;
	id<CAMetalDrawable> picture = [(CAMetalLayer *)self.layer nextDrawable];

	if (picture == nil) { return; }

	id<MTLCommandBuffer> commands = _canvas->draw_into(picture.texture, [&] {
		_scene->draw({state.position_ned_m, state.attitude, state.motors, state.in_the_air}, _before > 0. ? static_cast<float>(now - _before) : 0.f);
	});
	_before = now;
	[commands presentDrawable:picture];
	[commands commit];
}

@end

// Native UIControl highlighting is visible throughout the actual press.
@interface FlightButton : UIButton
@property(nonatomic, copy) NSString *symbol;
@end

@implementation FlightButton

- (void)refresh
{
	if (!self.symbol) { return; }

	UIColor *const ink = colour(0x2e3138);
	UIColor *const green = colour(0x81c341);
	const BOOL active = self.highlighted || self.selected;
	self.backgroundColor = active ? ink : self.enabled ? green : [UIColor.whiteColor colorWithAlphaComponent:0.86];
	self.tintColor = self.selected ? green : self.highlighted ? UIColor.whiteColor : ink;
	[self setTitleColor:active ? UIColor.whiteColor : ink forState:UIControlStateNormal];
	[self setTitleColor:UIColor.whiteColor forState:UIControlStateHighlighted];
	[self setTitleColor:ink forState:UIControlStateDisabled];
	[self setTitleColor:UIColor.whiteColor forState:UIControlStateSelected | UIControlStateDisabled];
	UIImageSymbolConfiguration *const style = [UIImageSymbolConfiguration configurationWithPointSize:19. weight:UIImageSymbolWeightSemibold];
	[self setImage:[UIImage systemImageNamed:self.selected ? @"checkmark.circle.fill" : self.symbol withConfiguration:style] forState:UIControlStateNormal];
	self.transform = self.highlighted ? CGAffineTransformMakeScale(0.93, 0.93) : CGAffineTransformIdentity;
}

- (void)setHighlighted:(BOOL)value
{
	[super setHighlighted:value];
	[self refresh];
}

- (void)setEnabled:(BOOL)value
{
	[super setEnabled:value];
	[self refresh];
}

- (void)setSelected:(BOOL)value
{
	[super setSelected:value];
	[self refresh];
}

@end

@interface FlightController : UIViewController
@end

@implementation FlightController {
	std::unique_ptr<Flight> _flight;
	SceneView *_scene;
	UILabel *_mode, *_height, *_time;
	NSMutableArray<FlightButton *> *_buttons;
	std::string _logged;
	int _pictures;
	CFTimeInterval _counted;
}

- (BOOL)prefersHomeIndicatorAutoHidden { return YES; }
- (UIInterfaceOrientationMask)supportedInterfaceOrientations { return UIInterfaceOrientationMaskLandscapeRight; }

- (UILabel *)labelAt:(CGPoint)place size:(CGFloat)size weight:(UIFontWeight)weight colour:(uint32_t)rgb text:(NSString *)text
{
	UILabel *const label = [[UILabel alloc] initWithFrame:CGRectMake(place.x, place.y, 560., size * 1.25)];
	label.font = [UIFont monospacedDigitSystemFontOfSize:size weight:weight];
	label.textColor = colour(rgb);
	label.text = text;
	[self.view addSubview:label];
	return label;
}

- (void)down:(FlightButton *)button
{
	note([NSString stringWithFormat:@"down %@", button.accessibilityIdentifier]);
}

- (void)press:(FlightButton *)button
{
	if (_flight->request(static_cast<Flight::Action>(button.tag))) {
		button.enabled = NO;
		note([NSString stringWithFormat:@"request %@", button.accessibilityIdentifier]);
	}
}

- (void)viewDidLoad
{
	[super viewDidLoad];
	self.view.backgroundColor = colour(0xcfdce4);
	_scene = [[SceneView alloc] initWithFrame:self.view.bounds];
	_scene.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
	[self.view addSubview:_scene];
	// Large letters: the picture of this screen is shown small. The camera of the phone is to the left of them
	const CGFloat x = 64.;
	UIView *const accent = [[UIView alloc] initWithFrame:CGRectMake(x - 15., 19., 7., 28.)];
	accent.backgroundColor = colour(0x81c341);
	[self.view addSubview:accent];
	[self labelAt:CGPointMake(x, 14.) size:25. weight:UIFontWeightSemibold colour:0x2e3138 text:@"PX4 runs inside this app"];
	_mode = [self labelAt:CGPointMake(x, 45.) size:42. weight:UIFontWeightSemibold colour:0x2e3138 text:@""];
	[self labelAt:CGPointMake(x, 103.) size:24. weight:UIFontWeightMedium colour:0x5d6f7d text:@"Height"];
	[self labelAt:CGPointMake(x + 146., 103.) size:24. weight:UIFontWeightMedium colour:0x5d6f7d text:@"Simulated time"];
	_height = [self labelAt:CGPointMake(x, 132.) size:30. weight:UIFontWeightSemibold colour:0x2e3138 text:@""];
	_time = [self labelAt:CGPointMake(x + 146., 132.) size:30. weight:UIFontWeightSemibold colour:0x2e3138 text:@""];

	_mode.accessibilityIdentifier = @"flight-mode";
	_buttons = [NSMutableArray new];
	NSArray<NSString *> *const names = @[@"Take off", @"Fly out", @"Fly back", @"Land"];
	NSArray<NSString *> *const symbols = @[@"arrow.up", @"arrow.up.right", @"arrow.uturn.backward", @"arrow.down.to.line"];
	NSArray<NSString *> *const identifiers = @[@"takeoff", @"out", @"back", @"land"];

	for (NSUInteger i = 0; i < names.count; i++) {
		FlightButton *const button = [[FlightButton alloc] initWithFrame:CGRectMake(x + (i % 2) * 140., 195. + (i / 2) * 70., 130., 58.)];
		button.layer.cornerRadius = 15.;
		button.layer.cornerCurve = kCACornerCurveContinuous;
		button.titleLabel.font = [UIFont systemFontOfSize:19. weight:UIFontWeightSemibold];
		button.tag = i;
		button.accessibilityIdentifier = identifiers[i];
		button.accessibilityLabel = names[i];
		button.symbol = symbols[i];
		[button setTitle:[@"  " stringByAppendingString:names[i]] forState:UIControlStateNormal];
		[button addTarget:self action:@selector(down:) forControlEvents:UIControlEventTouchDown];
		[button addTarget:self action:@selector(press:) forControlEvents:UIControlEventTouchUpInside];
		button.enabled = NO;
		[self.view addSubview:button];
		[_buttons addObject:button];
	}

	px4_sitl::Options options;
	options.place = px4_sitl::Place::ThisProcess;
	options.etc = std::string{[NSBundle mainBundle].privateFrameworksPath.UTF8String} + "/px4.framework/etc";
	options.ports = px4_sitl::Ports::Closed; // no MAVLink sockets or ROS 2 middleware
	options.folder = std::string{NSHomeDirectory().UTF8String} + "/Documents/vehicle";
	options.environment = {"PX4_PARAM_MIS_TAKEOFF_ALT=2.0", "PX4_PARAM_MPC_TKO_RAMP_T=1.5", "PX4_PARAM_MPC_ACC_HOR=5", "PX4_PARAM_MPC_JERK_AUTO=10"}; // a lively flight
	_flight.reset(new Flight(options));
	CADisplayLink *const clock = [CADisplayLink displayLinkWithTarget:self selector:@selector(picture)];
	clock.preferredFrameRateRange = CAFrameRateRangeMake(25.f, 30.f, 25.f);
	[clock addToRunLoop:[NSRunLoop mainRunLoop] forMode:NSRunLoopCommonModes];
}

- (void)picture
{
	const Flight::State state = _flight->state();
	[_scene draw:state];

	for (FlightButton *button in _buttons) {
		const BOOL enabled = state.enabled == static_cast<Flight::Action>(button.tag);
		const BOOL complete = static_cast<unsigned>(button.tag) < state.completed;

		if (button.selected != complete) { button.selected = complete; }
		if (button.enabled != enabled) { button.enabled = enabled; }
	}

	_mode.text = @(state.text.c_str());
	_height.text = [NSString stringWithFormat:@"%.1f m", static_cast<double>(std::max(state.height_m, 0.f))];
	_time.text = [NSString stringWithFormat:@"%.1f s", static_cast<double>(state.simulated_s)];

	if (state.text != _logged) {
		_logged = state.text;
		note([NSString stringWithFormat:@"%.1f s: %s", static_cast<double>(state.simulated_s), state.text.c_str()]);
	}

	_pictures++;
	const CFTimeInterval now = CACurrentMediaTime();

	if (now - _counted > 2.) {
		note([NSString stringWithFormat:@"%.1f pictures per second, the simulation runs at %.2f of reality", _pictures / (now - _counted), static_cast<double>(state.pace)]);
		_counted = now;
		_pictures = 0;
	}
}

@end

@interface AppDelegate : UIResponder <UIApplicationDelegate>
@property(nonatomic) UIWindow *window;
@end

@implementation AppDelegate

- (BOOL)application:(UIApplication *)application didFinishLaunchingWithOptions:(NSDictionary *)options
{
	application.idleTimerDisabled = YES;
	self.window = [[UIWindow alloc] initWithFrame:UIScreen.mainScreen.bounds];
	self.window.rootViewController = [FlightController new];
	[self.window makeKeyAndVisible];
	return YES;
}

@end

int main(int argc, char **argv)
{
	@autoreleasepool { return UIApplicationMain(argc, argv, nil, NSStringFromClass([AppDelegate class])); }
}
