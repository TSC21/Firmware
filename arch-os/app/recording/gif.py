#!/usr/bin/env python3
"""gif.py RECORDING SKIN FROM_S APP_S TO_S HEIGHT PICTURES_PER_SECOND LOSSY OUTPUT: the GIF from the recording of the screen

Around the phone and the emulator's tools the screen is black. A mask made from the skin puts a quiet colour there, with
the soft edge of the phone. Nothing inside the phone is touched, no time is cut out, and nothing runs faster than on the
screen. A GIF has 256 colours for a picture: the home screen gets its own, and so does the app, which begins at APP_S.
The environment names the programs FFMPEG and GIFSICLE.
"""
import glob, os, shutil, subprocess, sys, tempfile
from PIL import Image, ImageDraw

recording, skin, from_s, app_s, to_s, height, rate, lossy, output = sys.argv[1:10]
ffmpeg, gifsicle = os.environ.get('FFMPEG', 'ffmpeg'), os.environ.get('GIFSICLE', 'gifsicle')
AROUND = (233, 238, 243)
PHONE, DISPLAY, TOOLS = (14, 14), (24, 28), (613, 15, 52, 504)  # places in the recording, and of the display in the phone

back, mask = (Image.open(os.path.join(skin, name + '.png')).convert('RGBA') for name in ('back', 'mask'))
size = (TOOLS[0] + TOOLS[2] + 14, PHONE[1] + back.height + 14)
hole = Image.new('L', size, 0)  # what stays as it is
hole.paste(back.getchannel('A'), PHONE)
draw = ImageDraw.Draw(hole)
x, y = PHONE[0] + DISPLAY[0], PHONE[1] + DISPLAY[1]
draw.rectangle((x, y, x + mask.width - 1, y + mask.height - 1), fill=255)
draw.rounded_rectangle((TOOLS[0], TOOLS[1], TOOLS[0] + TOOLS[2] - 1, TOOLS[1] + TOOLS[3] - 1), 6, fill=255)
cover = Image.new('RGBA', size, AROUND + (255,))
cover.putalpha(hole.point(lambda a: 255 - a))


def run(*command): subprocess.run(command, check=True)


folder = tempfile.mkdtemp(dir=os.path.dirname(os.path.abspath(output)))
cover.save(folder + '/cover.png')
run(ffmpeg, '-y', '-loglevel', 'error', '-ss', from_s, '-to', to_s, '-i', recording, '-i', folder + '/cover.png', '-filter_complex',
    f'[0:v]crop={size[0]}:{size[1]}:0:0,format=rgb24[a];[a][1:v]overlay=format=rgb,fps={rate},scale=-2:{height}:flags=lanczos', folder + '/%04d.png')
count = len(glob.glob(folder + '/[0-9]*.png'))
first = round((float(app_s) - float(from_s)) * float(rate))
for name, start, number in (('home', 1, first), ('app', first + 1, count - first)):
    run(ffmpeg, '-y', '-loglevel', 'error', '-framerate', rate, '-start_number', str(start), '-i', folder + '/%04d.png', '-frames:v', str(number),
        '-vf', 'split[a][b];[a]palettegen=max_colors=256:stats_mode=full[p];[b][p]paletteuse=dither=none:diff_mode=rectangle', f'{folder}/{name}.gif')
run(gifsicle, '--no-warnings', '-O3', f'--lossy={lossy}', '--loopcount=0', folder + '/home.gif', folder + '/app.gif', '-o', output)
print(f'{output}: {os.path.getsize(output) / 1e6:.2f} MB, {count} pictures of {Image.open(folder + "/0001.png").size}, {count / float(rate):.1f} s')
shutil.rmtree(folder)
