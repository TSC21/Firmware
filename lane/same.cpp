// same PLACE PX4 ETC FOLDER FLIGHT INSTANCE: beside or inside
#include "same.hpp"
int main(int argc, char **argv)
{
	if (argc != 7) { return printf("same PLACE PX4 ETC FOLDER FLIGHT INSTANCE\n"); }
	px4_sitl::Options options; options.place = std::string(argv[1]) == "inside" ? px4_sitl::Place::ThisProcess : px4_sitl::Place::OwnProcess; options.px4 = argv[2]; options.etc = argv[3]; options.folder = argv[4]; options.instance = atoi(argv[6]);
	const std::string result = fly_same(options, argv[5]); printf("SAME %s %s\n", argv[1], result.c_str()); fflush(stdout); return result.compare(0, 4, "good") != 0;
}
