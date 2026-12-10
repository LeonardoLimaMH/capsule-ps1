#!/usr/bin/env python3
"""Reinsere o texto (japonês original ou tradução) nos arquivos do jogo gerados pelo build.

Entrada:
  - traducao/work/textos_jp.tsv (do extrair.py): posição, tamanho e texto original de cada texto;
  - traducao/textos/<idioma>.tsv (versionado, só o texto traduzido): id<TAB>texto[<TAB>nota].
    Texto vazio ou id ausente = mantém o original.
Base: build/*.exe do `make` (idênticos ao disco) e disc/MASTER/PSF/CHSRF*.BIN.
Saída: build/lang-<idioma>/ com a mesma estrutura de pastas do disco.

Idioma latino (en, pt...): o texto traduzido vira células de duas letras (idioma.py), com quebra de linha
automática; os pares ganham índices de glifo de kana/kanji e a fonte nova vai para o FIRST.CVT da saída.
O texto ainda tem de caber no espaço do original (em células; sobra = 0). Mudar endereços é da fase 4.

Uso: python3 traducao/ferramentas/inserir.py --idioma jp [--verificar]
  --verificar: (jp) confere que cada texto volta aos mesmos códigos e que os arquivos saem idênticos ao disco.
"""
import argparse
import csv
import hashlib
import pathlib
import struct
import sys

sys.path.insert(0, str(pathlib.Path(__file__).parent))
import glifos  # noqa: E402
import idioma  # noqa: E402
import cvt  # noqa: E402
import imagens  # noqa: E402
import fonte  # noqa: E402
import realocar  # noqa: E402

BASE = {"yuugi": ("build/yuugi.exe", "YUUGI.EXE"), "slpm": ("build/slpm.exe", "SLPM_860.96"),
        "etc": ("build/etc.exe", "MASTER/PSF/ETC.BIN"), "raise": ("build/raise.exe", "MASTER/PSF/RAISE.BIN"),
        "chess": ("build/chess.exe", "MASTER/PSF/CHESS.BIN")}
for _n in range(1, 9):
    BASE[f"chsrf{_n}"] = (f"disc/MASTER/PSF/CHSRF{_n}.BIN", f"MASTER/PSF/CHSRF{_n}.BIN")
FONTE = ("disc/MASTER/CDROM/FIRST.CVT", "MASTER/CDROM/FIRST.CVT", 0x80110000)
# o V_ASC.CVT tem outra cópia da fonte (mesmas páginas da VRAM, kanji um pouco diferentes), carregada nas telas de
# batalha: sem os pares nele, nomes e textos do tabuleiro do chess saíam com glifos japoneses (2º teste em emulador).
# Os pares vão nas duas; os índices que a tradução não usa ficam com o glifo original de cada arquivo.
FONTES = [FONTE, ("disc/MASTER/CDROM/V_ASC.CVT", "MASTER/CDROM/V_ASC.CVT", None)]


# RAISE func_800C0898: na mensagem 32 de cada personagem c (tabela D_80065310[16 + c]) o código escreve o dígito
# do canteiro (0xC3 + n) na posição D_80078BF0[c] (u8 no YUUGI). Na tradução a posição é a do {0} depois de <ED>.
DIGITO_TABELAS = (0x55B10 + 16 * 4, 8, 32)
DIGITO_POS = 0x80078BF0 - 0x8000F800


def digito_raise(prontos, dados, problemas):
    y = dados["yuugi"]
    o, n, k = DIGITO_TABELAS
    alvo = {}
    for c, tab in enumerate(struct.unpack_from("<%dI" % n, y, o)):
        alvo[tab] = c
    linhas = {}
    for r, cels in prontos:
        if r["arquivo"] == "raise":
            linhas[int(r["endereco"], 16)] = (r, cels)
    if not linhas:
        return
    r0 = next(iter(linhas.values()))[0]
    base = int(r0["endereco"], 16) - int(r0["offset"], 16)
    buf = dados["raise"]
    for tab, c in alvo.items():
        msg = struct.unpack_from("<I", buf, tab + 4 * k - base)[0]
        if msg not in linhas:
            continue
        r, cels = linhas[msg]
        try:
            ed = cels.index(0xFFED)
            pos = next(i for i in range(ed + 1, len(cels)) if cels[i] == 0 and type(cels[i]) is int)
        except (ValueError, StopIteration):
            problemas.append(f"{r['id']}: falta o lugar do dígito ({{0}} depois de <ED>)")
            continue
        if pos > 255:
            problemas.append(f"{r['id']}: dígito na posição {pos} (máximo 255)")
            continue
        y[DIGITO_POS + c] = pos


def sha1(b):
    return hashlib.sha1(b).hexdigest()


def carregar(caminho):
    return list(csv.DictReader(open(caminho, encoding="utf-8", newline=""), delimiter="\t", quoting=csv.QUOTE_NONE))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", default=".")
    ap.add_argument("--idioma", default="jp")
    ap.add_argument("--textos", default="traducao/work/textos_jp.tsv")
    ap.add_argument("--saida")
    ap.add_argument("--traducao", help="tsv da tradução (padrão: traducao/textos/<idioma>.tsv)")
    ap.add_argument("--verificar", action="store_true")
    a = ap.parse_args()
    root = pathlib.Path(a.root).resolve()
    saida = root / (a.saida or f"build/lang-{a.idioma}")
    rows = carregar(root / a.textos)

    trad = {}
    if a.idioma != "jp":
        f = root / (a.traducao or f"traducao/textos/{a.idioma}.tsv")
        if f.exists():
            for r in carregar(f):
                if r.get("texto"):
                    trad[r["id"]] = r["texto"]
        sem_id = set(trad) - {r["id"] for r in rows}
        if sem_id:
            print(f"AVISO: {len(sem_id)} ids da tradução não existem na planilha: {sorted(sem_id)[:5]}")

    # 1. ida e volta do texto: decode(codigos) -> encode == codigos, para todas as linhas
    erros = []
    for r in rows:
        orig = [int(x, 16) for x in r["codigos"].split()]
        try:
            volta = glifos.encode(r["jp"])
        except glifos.ErroTexto as e:
            erros.append(f"{r['id']}: {e}")
            continue
        if volta != orig:
            erros.append(f"{r['id']}: texto não volta aos mesmos códigos")
    print(f"ida e volta do texto: {len(rows) - len(erros)}/{len(rows)} linhas exatas")
    for e in erros[:10]:
        print("  ERRO", e)

    # 2. grava os textos nas cópias dos arquivos
    dados = {k: bytearray((root / src).read_bytes()) for k, (src, _) in BASE.items()}
    originais = {k: bytes(v) for k, v in dados.items()}
    escritos, problemas = 0, []
    idioma.usar_idioma(a.idioma)
    fnt = idioma.Fonte() if a.idioma != "jp" else None
    prontos = []  # (linha, células)
    u8 = []  # (linha, variantes de células) dos textos u8: escolhidas juntas para economizar pares
    for r in rows:
        novo = trad.get(r["id"])
        if fnt is not None:
            if novo is None:
                continue                     # sem tradução: o arquivo já tem o original
            try:
                cels, extra = idioma.preparar(r, novo)
            except (idioma.Erro, glifos.ErroTexto) as e:
                problemas.append(f"{r['id']}: {e}")
                continue
            if extra and "quebra" in extra:
                arq, o, v = extra["quebra"]
                dados[arq][o] = v
            if r["tipo"] in idioma.TIPOS_LARGOS:
                cels = glifos.encode(novo)
                ok = set(idioma.LETRAS_LARGAS) | set(range(194, 204)) | {0}
                if any(c not in ok for c in cels) or len(cels) > int(r["unidades"]):
                    problemas.append(f"{r['id']}: apelido só com A-Z, 0-9 e espaço, até {r['unidades']} letras")
                    continue
                prontos.append((r, cels))
                continue
            if r["bits"] == "8":
                u8.append((r, idioma.variantes_u8(novo, int(r["unidades"]))))
                continue
            prontos.append((r, cels))
            continue
        if r["confianca"] != "alta" and novo is None:
            continue
        try:
            prontos.append((r, glifos.encode(novo if novo is not None else r["jp"])))
        except glifos.ErroTexto as e:
            problemas.append(f"{r['id']}: {e}")
    if fnt is not None:
        comuns = idioma.comuns_u16([c for r, c in prontos])
        for (r, _), cels in zip(u8, idioma.escolher_u8([v for _, v in u8], comuns)):
            fnt.registrar(cels, True)
            prontos.append((r, cels))
        idioma.resolver([c for r, c in prontos])
        for r, cels in prontos:
            if r["bits"] != "8":
                fnt.registrar(cels, False)
        try:
            npar, nlet = fnt.alocar()
            print(f"fonte: {npar} pares de letras (fonte grande), {nlet} letras (fonte pequena)")
        except idioma.Erro as e:
            sys.exit(f"ERRO na fonte: {e}")
        digito_raise(prontos, dados, problemas)
        idioma.patch_codigo(fnt, dados, problemas)
        idioma.teclado(dados, problemas)
        idioma.titulo_save(dados, a.idioma, problemas)
        prontos = [(r, fnt.codigos(c)) for r, c in prontos]
        _, campos = idioma.tamanhos(prontos, dados, idioma.MEM, problemas)
        escritos += len(campos)
        prontos = [(r, c) for r, c in prontos if not (r["arquivo"] == "etc" and r["endereco"] in campos)]
        # falas CHSRF: regrava o arquivo inteiro com os tamanhos novos
        avisos = []
        # o YUUGI.EXE guarda o endereço da tabela de ponteiros de cada CHSRF (D_80065310[0..7]): se a tabela
        # mudar de lugar, o ponteiro do YUUGI tem que acompanhar
        yo, yn = realocar.CHSRF_TABELAS_YUUGI
        tabelas = list(struct.unpack_from("<%dI" % yn, dados["yuugi"], yo))
        novas_tab = list(tabelas)
        for k in [k for k in BASE if k.startswith("chsrf")]:
            novas = {int(r["offset"], 16): c for r, c in prontos if r["arquivo"] == k}
            if not novas:
                continue
            novo, _ = realocar.chsrf(bytes(dados[k]), novas)
            if len(novo) > realocar.CHSRF_MAX:
                problemas.append(f"{k}: {len(novo)} bytes, cabem {realocar.CHSRF_MAX} (buffer de carga)")
                continue
            velha = realocar.CHSRF_BASE + realocar.chsrf_tabela(bytes(dados[k]))[1]
            if tabelas.count(velha) != 1:
                problemas.append(f"{k}: tabela 0x{velha:08X} não achada (uma vez) em D_80065310 do YUUGI")
                continue
            novas_tab[tabelas.index(velha)] = realocar.CHSRF_BASE + realocar.chsrf_tabela(novo)[1]
            dados[k] = bytearray(novo)
            escritos += len(novas)
        struct.pack_into("<%dI" % yn, dados["yuugi"], yo, *novas_tab)
        prontos = [(r, c) for r, c in prontos if not r["arquivo"].startswith("chsrf")]
        # mensagens alcançadas só por tabelas de ponteiros: redistribui no espaço somado das originais
        resto = []
        for k in BASE:
            mov = [(r, c) for r, c in prontos if r["arquivo"] == k and realocar.movel(r)]
            sobra = realocar.realocar(dados[k], mov, avisos)
            escritos += len(mov) - len(sobra)
            resto += sobra
        prontos = [(r, c) for r, c in prontos if not realocar.movel(r)] + resto
        for av in avisos:
            print("  AVISO", av)
    for r, codes in prontos:
        cap, off, buf = int(r["unidades"]), int(r["offset"], 16), dados[r["arquivo"]]
        extra = idioma.capacidade(r)
        if extra > cap:
            w = 1 if r["bits"] == "8" else 2
            if any(originais[r["arquivo"]][off + w * cap:off + w * extra]):
                problemas.append(f"{r['id']}: espaço extra ({extra} unidades) não está vazio no original")
            else:
                cap = extra
        if len(codes) > cap:
            problemas.append(f"{r['id']}: {len(codes)} unidades, cabem {cap}")
            continue
        codes = codes + [0] * (cap - len(codes))
        if r["bits"] == "8":
            if max(codes) > 0xFF:
                problemas.append(f"{r['id']}: texto u8 só aceita índices até 255")
                continue
            buf[off:off + cap] = bytes(codes)
        else:
            buf[off:off + 2 * cap] = struct.pack("<%dH" % cap, *codes)
        escritos += 1
    print(f"textos gravados: {escritos} ({len(trad)} traduzidos)")
    for p in problemas[:20]:
        print("  PROBLEMA", p)
    if len(problemas) > 20:
        print(f"  ... e mais {len(problemas) - 20}")
    if fnt is not None:
        trocados = set(fnt.grande.values()) - {0}
        sobra = [r["id"] for r in rows if r["confianca"] == "alta" and r["id"] not in trad
                 and trocados & {int(x, 16) for x in r["codigos"].split()}]
        if sobra:
            print(f"  AVISO: {len(sobra)} textos ainda em japonês usam glifos trocados pela fonte latina")

    # 3. saída e comparação com o disco original
    iguais = True
    for k, (src, dst) in BASE.items():
        out = saida / dst
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_bytes(bytes(dados[k]))
        orig = (root / "disc" / dst).read_bytes()
        same = sha1(dados[k]) == sha1(orig)
        iguais &= same
        print(f"  {'[IGUAL]' if same else '[MUDOU]'} {dst:24} sha1={sha1(dados[k])}")
    if fnt is not None:
        for src, dst, base in FONTES:
            orig = (root / src).read_bytes()
            arq = cvt.CVT(orig, base or struct.unpack_from("<I", orig, 0x4C)[0])
            pags = {x: arq.imagem(x, 384) for x in idioma.PAGINAS_G + idioma.PAGINAS_P}
            novo = arq.regravar(fnt.paginas(pags))
            out = saida / dst
            out.parent.mkdir(parents=True, exist_ok=True)
            out.write_bytes(novo)
            aviso = "" if len(novo) <= len(orig) else "  AVISO: maior que o original"
            print(f"  [FONTE] {dst:24} {len(orig)} -> {len(novo)} bytes{aviso}")
        fontes = {dst for _, dst, _ in FONTES}
        # palavras desenhadas como imagem (fase 5): traducao/textos/imagens_<idioma>.py
        esp = root / "traducao" / "textos" / f"imagens_{a.idioma}.py"
        if esp.exists():
            ns = {}
            exec(compile(esp.read_text(encoding="utf-8"), str(esp), "exec"), ns)
            probs, mapa = [], {}
            cdrom = root / "disc" / "MASTER" / "CDROM"
            # 1ª passada: os arquivos com grupos próprios montam o mapa de páginas traduzidas
            for nome, grupos in ns["IMAGENS"].items():
                imagens.aplicar((cdrom / nome).read_bytes(), grupos, probs, nome, mapa)
            def gravar_cvt(rel, novo):
                (saida / rel).parent.mkdir(parents=True, exist_ok=True)
                (saida / rel).write_bytes(novo)
                orig = (root / "disc" / rel).read_bytes()
                aviso = "" if len(novo) <= len(orig) else "  AVISO: maior que o original"
                print(f"  [IMAGEM] {rel:24} {len(orig)} -> {len(novo)} bytes{aviso}")

            # 2ª passada: todo CVT recebe os seus grupos e as páginas iguais às traduzidas em outros arquivos
            pacotes = []
            for arq_cvt in sorted(cdrom.glob("*.CVT")):
                nome, rel = arq_cvt.name, f"MASTER/CDROM/{arq_cvt.name}"
                if len(imagens.partes_pacote(arq_cvt.read_bytes())) > 1:
                    pacotes.append(arq_cvt)   # montado no fim, a partir das partes traduzidas
                    if nome in ns["IMAGENS"]:
                        probs.append(f"{nome}: é um pacote de CVT; os grupos vão nos arquivos das partes")
                    continue
                # FIRST.CVT e V_ASC.CVT já foram regravados acima (fonte); os outros partem sempre do disco original
                velho = (saida / rel).read_bytes() if rel in fontes else arq_cvt.read_bytes()
                try:
                    novo = imagens.aplicar(velho, ns["IMAGENS"].get(nome, []), probs, nome, mapa)
                except (struct.error, IndexError, KeyError) as e:
                    novo = velho
                    if nome in ns["IMAGENS"]:
                        probs.append(f"{nome}: {e}")
                if novo == velho:
                    continue
                gravar_cvt(rel, novo)
            # áreas copiadas entre arquivos que dividem uma página da VRAM (COPIAS em imagens_<idioma>.py)
            # (um 5º item {"refazer": False} copia sobre o arquivo já traduzido em vez de refazê-lo a partir do disco:
            # necessário quando o destino teve partes de sprite reapontadas, que a regravação a partir do disco perderia)
            for dst_nome, pagina, src_nome, ret, *op in ns.get("COPIAS", []):
                rs, rd = f"MASTER/CDROM/{src_nome}", f"MASTER/CDROM/{dst_nome}"
                fd = saida / rd if (saida / rd).exists() else root / "disc" / rd
                orig = (root / "disc" / rd).read_bytes() if (op[0] if op else {}).get("refazer", True) else None
                novo = imagens.copiar_area(fd.read_bytes(), (saida / rs).read_bytes(), pagina, ret, orig)
                if orig is not None:   # refeito a partir do disco: repõe as mudanças na tabela de sprites
                    novo = imagens.aplicar_sprites(novo, ns["IMAGENS"].get(dst_nome, []), probs, dst_nome)
                gravar_cvt(rd, novo)
            # pacotes: cada parte igual a um CVT avulso vira a versão traduzida dele, no MESMO offset (completada
            # com zeros); as outras partes só recebem a propagação das páginas traduzidas
            avulsos = {f.read_bytes(): f.name for f in cdrom.glob("*.CVT") if f not in pacotes}
            for arq_cvt in pacotes:
                nome, rel = arq_cvt.name, f"MASTER/CDROM/{arq_cvt.name}"
                orig = arq_cvt.read_bytes()
                novo = bytearray()
                for ini, fim in imagens.partes_pacote(orig):
                    parte = orig[ini:fim]
                    av = avulsos.get(parte)
                    if av:
                        f = saida / "MASTER" / "CDROM" / av
                        nova = f.read_bytes() if f.exists() else parte
                    else:
                        try:
                            nova = imagens.aplicar(parte, [], probs, f"{nome}@{ini:#x}", mapa)
                        except (struct.error, IndexError, KeyError):
                            nova = parte
                    if len(nova) > len(parte):
                        probs.append(f"{nome}@{ini:#x}: parte traduzida maior que o original ({len(nova)} > {len(parte)})")
                        nova = parte
                    novo += nova + b"\0" * (len(parte) - len(nova))
                if bytes(novo) != orig:
                    gravar_cvt(rel, bytes(novo))
            # CVT com cópia dentro de um executável: a cópia recebe a versão traduzida (mesmo tamanho)
            for exe, off, nome in imagens.EMBUTIDOS:
                cvt_orig = (cdrom / nome).read_bytes()
                cvt_novo = saida / "MASTER" / "CDROM" / nome
                if not cvt_novo.exists():
                    continue
                cvt_novo = cvt_novo.read_bytes()
                b = bytearray((saida / exe).read_bytes())
                if bytes(b[off:off + len(cvt_orig)]) != cvt_orig or len(cvt_novo) != len(cvt_orig):
                    probs.append(f"{exe}: a cópia do {nome} em {off:#x} não confere (ou o tamanho mudou)")
                    continue
                b[off:off + len(cvt_novo)] = cvt_novo
                (saida / exe).write_bytes(bytes(b))
                print(f"  [IMAGEM] {exe:24} cópia do {nome} em {off:#x}")
            for p in probs:
                print("  PROBLEMA", p)
            problemas += probs
    if a.verificar and (erros or problemas or not iguais):
        sys.exit("verificação falhou")
    if a.verificar:
        print("verificação OK: o texto extraído volta byte a byte para os arquivos do jogo")


if __name__ == "__main__":
    main()
