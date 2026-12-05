#!/usr/bin/env python3
"""Tabela de glifos da fonte do jogo (FIRST.CVT) e decodificador de texto.

A ordem dos glifos segue a do Shift-JIS, sem ゐゑヰヱ:
  0 espaço, 1..81 hiragana, 82..165 katakana, 166 ー, 167 〜, 168..193 A-Z, 194..203 0-9,
  204..207 ( ) [ ]. Kanji (243..809) e o resto dos símbolos ainda não estão transcritos (□).

Uso (lê o disco extraído do próprio usuário, não grava nada):
  glyphs.py etc               # rótulos que src/etc/*.c desenha com func_8001F1A8 (endereço e tamanho literais)
  glyphs.py arq ARQUIVO [N]   # decodifica os N primeiros u16 de um arquivo de disc/ (ex.: MASTER/PSF/CHSRF1.BIN)
"""
import pathlib
import re
import struct
import sys

ROOT = pathlib.Path(__file__).resolve().parents[3]
HIRA = [chr(c) for c in range(ord('ぁ'), ord('ん') + 1) if chr(c) not in 'ゐゑ']
KATA = [chr(c) for c in range(ord('ァ'), ord('ヶ') + 1) if chr(c) not in 'ヰヱ']
TABLE = [' '] + HIRA + KATA + ['ー', '〜'] + [chr(c) for c in range(65, 91)] \
    + [str(d) for d in range(10)] + list('()[]')
assert TABLE[81] == 'ん' and TABLE[161] == 'ヲ' and TABLE[168] == 'A' and TABLE[194] == '0'
CTRL = {0xFFEE: '<FIM>', 0xFFF0: '<LINHA>', 0xFFEB: '<PÁGINA>', 0xFFE0: '<VOZ>', 0xFFFF: ''}


def decode(codes):
    out = []
    for c in codes:
        if c in CTRL:
            out.append(CTRL[c])
        elif c >= 0xFF00:
            out.append('<%04X>' % c)
        else:
            out.append(TABLE[c] if c < len(TABLE) else '□')
    return ''.join(out)


def etc_labels():
    data = (ROOT / 'disc/MASTER/PSF/ETC.BIN').read_bytes()
    base = 0x80097800
    calls = set()
    for f in sorted((ROOT / 'src/etc').glob('*.c')):
        for m in re.finditer(r'func_8001F1A8\(([^;]*?)\);', f.read_text(errors='replace'), re.S):
            a = [x.strip() for x in re.split(r',(?![^()]*\))', m.group(1))]
            if len(a) != 9:
                continue
            sym = re.fullmatch(r'D_(800[9AB][0-9A-F]{4})', a[5])
            if sym and re.fullmatch(r'(0x)?[0-9A-Fa-f]+', a[7]) and a[6] in ('0', '1'):
                calls.add((int(sym.group(1), 16), int(a[7], 0), int(a[6]), f.stem))
    for addr, n, wide, src in sorted(calls):
        o = addr - base
        codes = struct.unpack('<%dH' % n, data[o:o + 2 * n]) if wide else data[o:o + n]
        print('%08X n=%-2d %s  [%s]' % (addr, n, decode(codes), src))


if __name__ == '__main__':
    if len(sys.argv) >= 2 and sys.argv[1] == 'etc':
        etc_labels()
    elif len(sys.argv) >= 3 and sys.argv[1] == 'arq':
        b = (ROOT / 'disc' / sys.argv[2]).read_bytes()
        n = int(sys.argv[3]) if len(sys.argv) > 3 else len(b) // 2
        print(decode(struct.unpack('<%dH' % n, b[:2 * n])))
    else:
        print(__doc__)
