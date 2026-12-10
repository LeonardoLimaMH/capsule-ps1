# Build com idioma (na raiz do worktree, dentro do container do toolchain como o build normal):
#   ./run.sh make -f traducao/Makefile              # IDIOMA=jp: build + reinserção do japonês + verificação byte a byte
#   ./run.sh make -f traducao/Makefile IDIOMA=en    # build + texto em inglês -> build/lang-en/
#   ./run.sh make -f traducao/Makefile IDIOMA=pt    # build + texto em português -> build/lang-pt/
# A variável é IDIOMA (LANG é a do locale do sistema).
IDIOMA ?= jp
PY ?= python3
F := traducao/ferramentas
W := traducao/work

.PHONY: all jogo textos idioma verificar

all: $(if $(filter jp,$(IDIOMA)),verificar,idioma)

# os 5 executáveis do decomp (precisam sair com os SHA-1 originais)
jogo:
	$(MAKE) -j10

textos: $(W)/textos_jp.tsv
$(W)/textos_jp.tsv: $(F)/extrair.py $(F)/glifos.py $(F)/kanji_first.tsv $(F)/revisao.tsv
	$(PY) $(F)/extrair.py --out $@

idioma: jogo textos
	$(PY) $(F)/inserir.py --idioma $(IDIOMA)

verificar: jogo textos
	$(PY) $(F)/inserir.py --idioma jp --verificar
