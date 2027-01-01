"""Check Eclipse on the actual ARM build, including its on-screen frame counters."""
import time
import sys
from pathlib import Path
from PIL import Image, ImageGrab
import melonds
from melonds import keys, matches, near, run, wait_for, xdo

archive = sys.argv[2].endswith('Archive.nds') if len(sys.argv) > 2 else False
bridge = sys.argv[2].endswith('Bridge.nds')
reboot = bridge and sys.argv[3:] == ['reboot']
resume = bridge and sys.argv[3:] == ['resume']
scale = int(sys.argv[3]) if archive and len(sys.argv) > 3 else 0
label = f'scale-{scale}' if scale else 'archive' if archive else 'eclipse'
if bridge:
    label = 'b-reboot' if reboot else 'b-resume' if resume else 'bridge'
reference = Image.open(label+'.ppm')
stats = Image.open('stats.ppm')
# The host test draws 01234567 and 89000000 in the first two numeric fields.
def glyph(frame, x, y):
    return frame.crop((x, y, x+7, y+12))


digits = [glyph(stats, 189+7*(n%8), 228+24*(n//8)) for n in range(10)]


# The clock uses the same ink on a lighter panel.
clock_digits = []
for digit in digits:
    cell = Image.new('RGB', digit.size, reference.getpixel((0, 0)))
    cell.paste(digit, mask=digit.convert('L').point(lambda v: 255 if v > 100 else 0))
    clock_digits.append(cell)


def read_number(frame, x, y, length):
    value = 0
    for i in range(length):
        cell = glyph(frame, x+7*i, y)
        hits = [n for n, ref in enumerate(clock_digits if y == 6 else digits) if matches(cell, ref)]
        if len(hits) != 1:
            return None
        value = value*10 + hits[0]
    return value


def compare(frame, expected, counters=False):
    # Only replace the four variable clock glyphs after validating their values.
    hour = read_number(frame, 211, 6, 2)
    minute = read_number(frame, 232, 6, 2)
    if hour is None or hour > 23 or minute is None or minute > 59:
        return False
    for x in (211, 232):
        area = (x, 6, x+14, 18)
        frame.paste(expected.crop(area), area)
    if counters:
        for y in range(228, 301, 24):
            if read_number(frame, 189, y, 8) is None:
                return False
            area = (189, y, 245, y+12)
            frame.paste(expected.crop(area), area)
    return matches(frame, expected)


def origin(screen):
    pixels = screen.load()
    # Find the lavender left edge of the selected row, then check both panels.
    for y in range(screen.height - 383):
        for x in range(screen.width - 255):
            if pixels[x+5, y+220][2] < 240:
                continue
            if all(near(pixels[x+i, y+j], reference.getpixel((i, j))) for i, j in
                   [(5, 220), (0, 0), (98, 90), (54, 75), (45, 214), (9, 230), (0, 383)]):
                box = (x, y, x+256, y+384)
                if compare(screen.crop(box), reference):
                    return box


def exercise():
    box = wait_for(origin, label+' startup mismatch', 25)
    x, y = box[:2]
    print(label, 'two 256x192 panels at', box)
    ImageGrab.grab().crop(box).save(label+'.png')
    xdo('mousemove', x+128, y+100, 'click', '1')
    xdo('windowfocus', xdo('search', '--onlyvisible', '--name', 'melonDS').splitlines()[-1])

    def check(state):
        expected = Image.open(state+'.ppm')
        wait_for(lambda s: compare(s.crop(box), expected, state.endswith('stats')), state)
        frame = ImageGrab.grab().crop(box)
        frame.save(state+'.png')
        print('Matched:', state)
        return frame

    def press(name, state):
        key = chr(97+keys.index(name))
        xdo('keydown', key)
        time.sleep(0.10)
        xdo('keyup', key)
        return check(state)

    def tap(tx, ty, state=None, drag_to=None):
        xdo('mousemove', x+tx, y+192+ty, 'mousedown', '1')
        time.sleep(0.12)
        if drag_to is not None:
            xdo('mousemove', x+tx, y+192+drag_to)
            time.sleep(0.12)
        # Scrolling is visible while held. Let the DS sample the release
        # before moving the pointer or starting another contact.
        xdo('mouseup', '1')
        time.sleep(0.12)
        xdo('mousemove', 0, 0)
        if state:
            check(state)

    def timings(state, minimum):
        frame = press('Start', state)
        frames, updates, peak, over = [read_number(frame, 189, y, 8) for y in range(228, 301, 24)]
        print(f'ARM {label}: {frames} frames, {updates} actions, peak {peak} us, {over} over 16.67 ms')
        if not (frames >= updates >= minimum and peak > 0 and over <= frames):
            raise RuntimeError('Invalid frame counters')
        return peak, over

    if bridge:
        if not reboot:
            if not resume:
                press('X', 'b-local')
                # Allow the emulator to flush the host disk through File > Quit.
                # The generic teardown forcibly kills a stalled process after 3 s.
                def windows():
                    return set(xdo('search', '--onlyvisible', '--name', '.*').splitlines())

                original = windows()
                xdo('mousemove', x+18, y-10, 'click', '1')
                time.sleep(0.3)
                # Target the last menu item directly. End may leave focus on the ROM list.
                try:
                    for popup in windows() - original:
                        geometry = dict(line.split('=', 1) for line in
                                        xdo('getwindowgeometry', '--shell', popup).splitlines())
                        if int(geometry['HEIGHT']) > 90 and int(geometry['WIDTH']) > 90:
                            xdo('mousemove', '--window', popup, 50, int(geometry['HEIGHT'])-11,
                                'click', '1')
                            break
                    time.sleep(0.5)
                    if melonds.emu.poll() is None:
                        xdo('key', 'Return')
                    assert melonds.emu.wait(timeout=8) == 0
                except Exception:
                    ImageGrab.grab().save('failure.png')
                    raise
                print('PASS: DS wrote a local favorite and melonDS closed cleanly')
                return
            press('A', 'b-detail')
            tap(78, 140, 'b-pc')
        print('PASS: Bridge', label)
        return

    if scale:
        tap(190, 12)
        for digit in str(scale-1):
            tap(241, 127 if digit == '9' else 102)
        tap(210, 180, label+'-found')
        peak, over = timings(label+'-stats', 3)
        if over or peak > 16666:
            raise RuntimeError('Search exceeded the frame budget for '+label)
        print('PASS: search and metrics for', scale)
        return

    if archive:
        def input_key(name):
            key = chr(97+keys.index(name))
            xdo('keydown', key)
            time.sleep(0.1)
            xdo('keyup', key)
            time.sleep(0.1)

        press('Right', 'a-page')
        press('Y', 'a-keys')
        input_key('Right')
        input_key('A')
        for tx, ty in [(241, 77), (70, 101)]:
            tap(tx, ty)
        check('a-input')
        press('Y', 'a-filter')
        tap(80, 37, 'a-card')
        press('B', 'a-filter')
        press('B', 'a-page')
        tap(190, 12, 'a-keys')
        for _ in range(2):
            tap(213, 102)
        tap(210, 180, 'a-none')
        tap(128, 120, 'a-page')
        timings('a-stats', 15)
        print('PASS: DLDI, nested files, accents, buttons, taps, no matches and position')
        return

    press('Right', 'page')
    press('R', 'favorite')
    press('A', 'starcard')
    press('X', 'empty')
    press('B', 'page')
    press('Down', 'other')
    press('A', 'card')
    press('B', 'other')
    tap(70, 145, 'drag', drag_to=81)
    tap(80, 66, 'tapped')
    tap(186, 178, 'marked')
    tap(51, 178, 'returned')
    tap(130, 12, 'newstar')
    tap(186, 178, 'empty')
    tap(131, 120, 'all')
    peak, over = timings('stats', 15)
    if over or peak > 16666:
        raise RuntimeError('Frame budget exceeded in the Eclipse navigation test')
    tap(50, 178, 'all')
    print('PASS: buttons, stylus, drag, empty favorites, card and return')


if __name__ == '__main__':
    config = ''
    if archive:
        card = Path(label if scale else 'archive-card').resolve()
        before = {p: p.read_bytes() for p in card.rglob('*') if p.is_file()}
        config = ('[DLDI]\nEnable = true\nImageSize = 1\nReadOnly = true\n'
                  f'FolderSync = true\nFolderPath = "{card}"\n')
    if bridge:
        card = Path('bridge-reboot' if reboot else 'bridge-card').resolve()
        before = {p: p.read_bytes() for p in card.rglob('*') if p.is_file()}
        config = ('[DLDI]\nEnable = true\nImageSize = 1\nReadOnly = false\n'
                  f'FolderSync = true\nFolderPath = "{card}"\n')
        if resume:
            # Reuse the exact DLDI disk written by ARM, without importing the host folder again.
            assert Path('config-bridge/melonDS/dldi.bin').is_file()
            config = '[DLDI]\nEnable = true\nImageSize = 1\nReadOnly = false\nFolderSync = false\n'
    run(exercise, config, 'bridge' if resume else label)
    if bridge:
        assert before and all(p.read_bytes() == data for p, data in before.items())
    if archive:
        assert before and before == {p: p.read_bytes() for p in card.rglob('*') if p.is_file()}
