from pathlib import Path
from tempfile import TemporaryDirectory
from playwright.sync_api import sync_playwright

with TemporaryDirectory() as tmp, sync_playwright() as pw:
    root = Path(tmp) / 'Juegos'
    (root / 'RPG').mkdir(parents=True)
    for name in ['RPG/Pokémon.NDS', 'Otro.nds', 'Otro.nds.sav']:
        (root / name).write_bytes(b'test')
    browser = pw.chromium.launch()
    print('Chromium', browser.version)
    p = browser.new_page()
    p.goto(Path(__file__).with_name('Companion.html').resolve().as_uri())
    p.set_input_files('#folder', root)
    assert p.locator('article').count() == 2
    p.fill('#query','pokemon')
    p.click('text=☆ Favorito')
    p.select_option('#view',label='Favoritos')
    p.click('text=Ocultar')
    assert not p.locator('article').count()
    with p.expect_download() as d:
        p.click('#save')
    p.reload()
    p.set_input_files('#folder', root)
    p.set_input_files('#restore', d.value.path())
    p.wait_for_selector('text=2 coincidencias')
    p.select_option('#view',label='Ocultos')
    assert 'Pokémon' in p.inner_text('article')
    assert '★' in p.inner_text('article')
    p.click('text=Mostrar')
    p.select_option('#view',label='Favoritos')
    assert p.locator('article').count() == 1
    invalid = Path(tmp) / 'invalid.tsv'
    invalid.write_bytes(b'NyxDS-v1\tstar\thidden\r\nJuegos/RPG/Pok\xc3\xa9mon.NDS\t0\t1\r\nJuegos/../X.nds\t1\t0')
    p.set_input_files('#restore', invalid)
    p.wait_for_selector('text=Línea 3')
    assert 'Pokémon' in p.inner_text('article')
    assert '★' in p.inner_text('article')
    assert all(f.read_bytes()==b'test' for f in root.rglob('*') if f.is_file())
    browser.close()
