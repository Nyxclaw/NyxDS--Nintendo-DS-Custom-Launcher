"""Run the actual .nds under melonDS 1.1 in an isolated Xvfb display on Linux."""
from pathlib import Path
import os
import subprocess as sp
import sys
import time

from PIL import Image, ImageChops, ImageGrab

keys = ['Left', 'Up', 'Down', 'Right', 'L', 'R', 'A', 'B', 'X', 'Y', 'Start', 'Select']
targets = [(32, 51), (224, 51), (128, 96), (32, 141), (224, 141)]


def xdo(*args):
    return sp.check_output(['xdotool', *map(str, args)], text=True).strip()


def near(pixel, color):
    return all(abs(a-b) <= 9 for a, b in zip(pixel, color))


def origin(screen):
    # Integer scaling, no gap. Locate by geometry and colors instead of assuming
    # a particular Qt menu height or desktop window decoration.
    pixels = screen.load()
    for y in range(screen.height - 383):
        for x in range(screen.width - 255):
            r, g, b = pixels[x+32, y+243]
            if r < 90 or g < 180 or b < 240:
                continue
            if all(near(pixels[x+i, y+j], idle.getpixel((i, j))) for i, j in
                   [(0, 0), (10, 10), (150, 55), (32, 243), (224, 333),
                    (128, 288), (18, 130), (255, 371)]):
                # Match exact alignment by comparing the complete frame.
                box = (x, y, x+256, y+384)
                frame = screen.crop(box)
                if matches(frame, idle):
                    return box
                diff = ImageChops.difference(frame, idle).point(lambda v: 255 if v > 9 else 0)
                if not hasattr(origin, 'reported'):
                    print('First candidate:', box, 'pixel mismatch bounds:', diff.getbbox())
                    origin.reported = True
    return None


def matches(frame, expected):
    delta = ImageChops.difference(frame, expected)
    return all(high <= 9 for low, high in delta.getextrema())


def wait_for(test, label, seconds=4):
    until = time.monotonic() + seconds
    while time.monotonic() < until:
        if emu.poll() is not None:
            raise RuntimeError(f'melonDS exited with {emu.returncode}')
        screen = ImageGrab.grab(xdisplay=os.environ['DISPLAY']).convert('RGB')
        value = test(screen)
        if value:
            return value
        time.sleep(0.06)
    screen.save('failure.png')
    print('Window list:', xdo('search', '--onlyvisible', '--name', '.*',
                              'getwindowname', '%@'))
    print('Most common colors:', sorted(screen.getcolors(100000), reverse=True)[:20])
    raise RuntimeError(label)


def exercise():
    x, y, right, bottom = box = wait_for(origin, 'No matching startup frame', 20)
    print('Booted NyxDS.nds, both 256x192 displays match the host renderer:', box)
    ImageGrab.grab().crop(box).save('inicio.png')
    xdo('mousemove', x+128, y+100, 'click', '1')
    xdo('windowfocus', xdo('search', '--onlyvisible', '--name', 'melonDS').splitlines()[-1])
    for i, name in enumerate(keys):
        col = i % 6
        px = x + (8+34*col if col < 4 else 144+52*(col-4)) + 5
        py = y + (117 if i < 6 else 152) + 5
        key = chr(97+i)
        xdo('keydown', key)
        wait_for(lambda s: near(s.getpixel((px, py)), (121, 207, 255)), name+' down')
        xdo('keyup', key)
        wait_for(lambda s: near(s.getpixel((px, py)), (50, 40, 88)), name+' up')
        print('Press and release:', name)
    for tx, ty in targets:
        xdo('mousemove', x+tx, y+192+ty, 'mousedown', '1')
        wait_for(lambda s: near(s.getpixel((x+tx-8, y+192+ty+6)), (133, 240, 207)),
                 f'Touch {tx},{ty}')
        xdo('mouseup', '1')
        wait_for(lambda s: matches(s.crop((x, y+192, x+123, y+219)),
                                   idle.crop((0, 192, 123, 219))), 'Stylus release')
        print('Touch and release:', tx, ty)
    xdo('mousemove', 0, 0)
    # During emulation the ADC may round coordinates differently. Compare every
    # pixel except the two numeric labels and verify they changed from idle.
    def finished(screen):
        frame = screen.crop(box)
        for left in (151, 211):
            area = (left, 202, left+18, 209)
            if matches(frame.crop(area), idle.crop(area)):
                return False
            frame.paste(complete.crop(area), area)
        return matches(frame, complete)
    wait_for(finished, 'Final frame did not report 12 buttons and 5 touches')
    ImageGrab.grab().crop(box).save('completo.png')
    print('PASS: 12/12 keys, 5/5 targets, both screens and completion state')


def run(exercise, extra_config="", label="foundation"):
    global emu
    config = Path('config-' + label).resolve()
    folder = config / 'melonDS'
    folder.mkdir(parents=True, exist_ok=True)
    # melonDS saves scalar preferences in Instance0 during boot. An implicit
    # parent of Window0 and Keyboard cannot hold them in its TOML serializer.
    (folder / 'melonDS.toml').write_text(
        extra_config + '[Screen]\nFilter = false\n[Emu]\nDirectBoot = true\n'
        '[Instance0]\n[Instance0.Window0]\nWidth = 352\nHeight = 480\nIntegerScaling = true\n'
        'ShowOSD = false\nScreenGap = 0\n[Instance0.Keyboard]\n' +
        ''.join(f'{name} = {65+i}\n' for i, name in enumerate(keys)))
    environment = dict(os.environ, XDG_CONFIG_HOME=str(config), SDL_AUDIODRIVER='dummy',
                       QT_QPA_PLATFORM='xcb', LIBGL_ALWAYS_SOFTWARE='1')
    emu = sp.Popen([sys.argv[1], str(Path(sys.argv[2]).resolve())], env=environment)
    try:
        exercise()
    finally:
        if emu.poll() is None:
            emu.terminate()
            try:
                emu.wait(timeout=3)
            except sp.TimeoutExpired:
                emu.kill()
                emu.wait()


if __name__ == '__main__':
    idle = Image.open('idle.ppm')
    complete = Image.open('complete.ppm')
    run(exercise)
