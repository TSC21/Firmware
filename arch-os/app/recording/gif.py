#!/usr/bin/env python3
"""gif.py RECORDING SKIN WINDOW FROM_S TO_S HEIGHT PICTURES_PER_SECOND QUALITY OUTPUT: the GIF from the recording of the screen

WINDOW: x,y,width of the emulator's window. Around the phone and its tool bar the screen is black. A mask made from the
skin puts a calm colour there, with the soft edge of the phone. Nothing inside the phone is touched, nothing is cut out
of the time, and nothing runs faster than on the screen.
The environment names the programs: FFMPEG, GIFSKI. FRAME: x, y of the display in the skin. BAR: x,y,width,height of the
emulator's tools on the screen.
"""
import glob, os, shutil, subprocess, sys, tempfile
from PIL import Image, ImageDraw

recording, skin, window, from_s, to_s, height, rate, quality, output = sys.argv[1:10]
ffmpeg, gifski = os.environ.get('FFMPEG', 'ffmpeg'), os.environ.get('GIFSKI', 'gifski')
AROUND, EDGE = (233, 238, 243), 14  # a quiet colour, and pixels around the phone
x, y, width = map(int, window.split(','))
back = Image.open(os.path.join(skin, 'back.png')).convert('RGBA')
scale = width / back.width
back = back.resize((width, round(back.height * scale)), Image.LANCZOS)
bar = tuple(map(int, os.environ.get('BAR', '0,0,0,0').split(',')))
left, top = x - EDGE, y - EDGE
size = (max(x + width, bar[0] + bar[2]) + EDGE - left, y + back.height + EDGE - top)

hole = Image.new('L', size, 0)  # what stays as it is
hole.paste(back.getchannel('A'), (x - left, y - top))
draw = ImageDraw.Draw(hole)
display = Image.open(os.path.join(skin, 'mask.png'))
frame = tuple(map(int, os.environ['FRAME'].split()))
corner = (x - left + frame[0] * scale, y - top + frame[1] * scale)
draw.rectangle((round(corner[0]), round(corner[1]), round(corner[0] + display.width * scale) - 1, round(corner[1] + display.height * scale) - 1), fill=255)
if bar[2]: draw.rounded_rectangle((bar[0] - left, bar[1] - top, bar[0] - left + bar[2] - 1, bar[1] - top + bar[3] - 1), 6, fill=255)
cover = Image.new('RGBA', size, AROUND + (255,))
cover.putalpha(hole.point(lambda a: 255 - a))

folder = tempfile.mkdtemp(dir=os.path.dirname(os.path.abspath(output)))
cover.save(folder + '/cover.png')
subprocess.run([ffmpeg, '-y', '-loglevel', 'error', '-ss', from_s, '-to', to_s, '-i', recording, '-i', folder + '/cover.png', '-filter_complex',
                f'[0:v]crop={size[0]}:{size[1]}:{left}:{top},format=rgb24[a];[a][1:v]overlay=format=rgb,fps={rate},scale=-2:{height}:flags=lanczos', folder + '/%04d.png'], check=True)
pictures = sorted(glob.glob(folder + '/[0-9]*.png'))
subprocess.run([gifski, '--quiet', '--fps', rate, '--quality', quality, '--width', str(Image.open(pictures[0]).width), '-o', output] + pictures, check=True)
print(f'{output}: {os.path.getsize(output) / 1e6:.2f} MB, {len(pictures)} pictures of {Image.open(pictures[0]).size}')
shutil.rmtree(folder)
