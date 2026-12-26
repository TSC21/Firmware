#!/usr/bin/env python3
"""frame.py DISPLAY_WIDTH FOLDER: the frame of a Pixel 8 from Android's own device art as a skin for the emulator, for a smaller display (the original has 1080 x 2400)"""
import io, os, sys, tarfile, time, urllib.request
from PIL import Image

URL = 'https://android.googlesource.com/platform/tools/adt/idea/+archive/refs/heads/mirror-goog-studio-main/artwork/resources/device-art-resources/pixel_8.tar.gz'
width, folder = int(sys.argv[1]), sys.argv[2]
scale = width / 1080
for attempt in range(6):
    try:
        data = urllib.request.urlopen(URL, timeout=60).read()
        break
    except OSError as error:
        print(error)
        time.sleep(10)
art = tarfile.open(fileobj=io.BytesIO(data))
os.makedirs(folder, exist_ok=True)
size = {}
for name in ('back', 'mask'):
    image = Image.open(io.BytesIO(art.extractfile(name + '.webp').read())).convert('RGBA')
    size[name] = (round(image.width * scale), round(image.height * scale))
    image.resize(size[name], Image.LANCZOS).save(f'{folder}/{name}.png')
x, y = round(49 * scale), round(55 * scale)  # of the display in the frame
layout = f'''parts {{
  device {{
    display {{
      width {size['mask'][0]}
      height {size['mask'][1]}
      x 0
      y 0
    }}
  }}
  portrait {{
    background {{
      image back.png
    }}
    foreground {{
      mask mask.png
      cutout hole
    }}
  }}
}}
layouts {{
  portrait {{
    width {size['back'][0]}
    height {size['back'][1]}
    event EV_SW:0:1
    part1 {{
      name portrait
      x 0
      y 0
    }}
    part2 {{
      name device
      x {x}
      y {y}
    }}
  }}
}}
'''
open(f'{folder}/layout', 'w').write(layout)
print(f'frame {size["back"]}, display {size["mask"]} at {x}, {y}')
