# Nomes dos Monstros — Referência (`en.tsv` × Yugipedia)

Este arquivo compara os nomes dos **103 monstros** atualmente presentes em [`en.tsv`](en.tsv) (colunas `monstro` do `YUUGI` e `nome de monstro (ETC)` do `ETC`) com os nomes de referência da página [List of Yu-Gi-Oh! Monster Capsule: Breed and Battle monsters](https://yugipedia.com/wiki/List_of_Yu-Gi-Oh!_Monster_Capsule:_Breed_and_Battle_monsters) (Yugipedia / Yu-Gi-Oh! Wiki).

## Situação (aplicado em 2026-12-09)

Os nomes da Yugipedia foram adotados no `en.tsv` (tabela do YUUGI, tabela do ETC, perfis, itens e créditos que citam
o monstro): **99 de 103** iguais à referência. Os outros 4 não cabem nas 8 células (16 letras) do nome no
YUUGI (`D_80063940`, texto u8 de pares de letras) e ficaram com uma forma curta:

- #6 **Fiddler Crab King** → `Fiddler King`
- #60 **Tortoiseshell Meowball** → `Calico Meowball`
- #93 **Blackland Fire Dragon** → `Blackland Dragon`
- #94 **Blue-Eyes White Dragon** → `Blue-Eyes Dragon`

Como foi feito: só texto, trocando o nome por palavra inteira em todo o `en.tsv`
(o nome antigo também aparecia em perfis, no item "… Food" e nos créditos do concurso de leitores). O limite real
de cada nome é o da tabela do YUUGI (8 células); a do ETC tem 9 (`CAPACIDADE_TABELA`). A fonte de pares continuou
cabendo (ver `traducao/README.md`, "Fonte de pares").

## Português (`pt.tsv`)

O português usa os **mesmos nomes da tabela abaixo** (os do inglês, da Yugipedia), em perfis, itens e créditos.
Adaptar os nomes para o português fica para depois. Se for feito, valem os mesmos limites (16 letras no YUUGI, 18 no
ETC) e o mesmo cuidado com a fonte de pares: os nomes do YUUGI são textos u8, que só usam os 210 pares abaixo do índice 256
(ver `traducao/GUIA.md`).

## Tabela completa (103 monstros)

| # | Japonês | Em `en.tsv` (YUUGI e ETC) | Referência (Yugipedia / Wiki) | Status |
|---:|---|---|---|---|
| 1 | ラッキッキー | `Luckicky` | **Luckicky** | Igual |
| 2 | チョッキング | `Crab King` | **Crab King** | Igual |
| 3 | ハッピッピー | `Hapippy` | **Hapippy** | Igual |
| 4 | イカニンジャ | `Ninja Squid` | **Ninja Squid** | Igual |
| 5 | ホーリーエルフ | `Mystical Elf` | **Mystical Elf** | Igual |
| 6 | シオマネキング | `Fiddler King` | **Fiddler Crab King** | Adaptado |
| 7 | ハンターホエール | `Hunter Whale` | **Hunter Whale** | Igual |
| 8 | マリナック | `Marinak` | **Marinak** | Igual |
| 9 | ヒトデマサ | `Mister Starfish` | **Mister Starfish** | Igual |
| 10 | スウィータ | `Sweeter` | **Sweeter** | Igual |
| 11 | ぴよボム | `Chick Bomb` | **Chick Bomb** | Igual |
| 12 | メーロラ | `Melora` | **Melora** | Igual |
| 13 | ハンプダン | `Hampton` | **Hampton** | Igual |
| 14 | タイホーン | `Tyhone` | **Tyhone** | Igual |
| 15 | ハットポッポ | `Hat Bobo` | **Hat Bobo** | Igual |
| 16 | トッポー | `Toppo` | **Toppo** | Igual |
| 17 | チュンチュン | `Chun-Chun` | **Chun-Chun** | Igual |
| 18 | ピッピー | `Pippy` | **Pippy** | Igual |
| 19 | スダレン | `Sudarren` | **Sudarren** | Igual |
| 20 | トリガン | `Torigun` | **Torigun** | Igual |
| 21 | ビックロウ | `Beacrow` | **Beacrow** | Igual |
| 22 | ピンカー | `Pinker` | **Pinker** | Igual |
| 23 | ワイズマン | `Wiseman` | **Wiseman** | Igual |
| 24 | ソニックアイ | `Sonic Eye` | **Sonic Eye** | Igual |
| 25 | フラッシュアイ | `Flash Eye` | **Flash Eye** | Igual |
| 26 | ガメコッツ | `Bone Turtle` | **Bone Turtle** | Igual |
| 27 | ゾイド－Ｍ | `Zoid "M"` | **Zoid "M"** | Igual |
| 28 | どくろっぴ | `Skull Shell` | **Skull Shell** | Igual |
| 29 | レッドヘッド | `Red Head` | **Red Head** | Igual |
| 30 | ダイナソーウイング | `Dinosaur Wing` | **Dinosaur Wing** | Igual |
| 31 | ガンボ | `Gumbo` | **Gumbo** | Igual |
| 32 | ゾット | `Zott` | **Zott** | Igual |
| 33 | シマレオン | `Simaleon` | **Simaleon** | Igual |
| 34 | ハシリトカゲ | `Runner Lizard` | **Runner Lizard** | Igual |
| 35 | カメタル | `Metal Turtle` | **Metal Turtle** | Igual |
| 36 | コブラーダ | `Cobrada` | **Cobrada** | Igual |
| 37 | ブルーヘッド | `Blue Head` | **Blue Head** | Igual |
| 38 | カッパマン | `Kappa Man` | **Kappa Man** | Igual |
| 39 | ソーン | `Thorn` | **Thorn** | Igual |
| 40 | バンブーマン | `Bamboo Man` | **Bamboo Man** | Igual |
| 41 | マンドラゴン | `Mandragon` | **Mandragon** | Igual |
| 42 | キャロットラゴン | `Carrotragon` | **Carrotragon** | Igual |
| 43 | アイマウス | `Eye Mouth` | **Eye Mouth** | Igual |
| 44 | ロリズリー | `Lolisly` | **Lolisly** | Igual |
| 45 | フラワーマン | `Flower Man` | **Flower Man** | Igual |
| 46 | ナメヨチコ | `Nameyochiko` | **Nameyochiko** | Igual |
| 47 | トライビーンズ | `Tribeans` | **Tribeans** | Igual |
| 48 | スマイリー | `Smiley` | **Smiley** | Igual |
| 49 | トラップラント | `Traplant` | **Traplant** | Igual |
| 50 | ヤッシー | `Palmey` | **Palmey** | Igual |
| 51 | スワピロー | `Swapiro` | **Swapiro** | Igual |
| 52 | ロッキー | `Rocky` | **Rocky** | Igual |
| 53 | ロップ | `Ropp` | **Ropp** | Igual |
| 54 | モグリン | `Mogley` | **Mogley** | Igual |
| 55 | ノーミソスライム | `Brain Slime` | **Brain Slime** | Igual |
| 56 | ナマハーゲン | `Nama Hargen` | **Nama Hargen** | Igual |
| 57 | ニャンタマ | `Meowball` | **Meowball** | Igual |
| 58 | バッティー | `Batty` | **Batty** | Igual |
| 59 | ミミー | `Mimmy` | **Mimmy** | Igual |
| 60 | ミケニャンタマ | `Calico Meowball` | **Tortoiseshell Meowball** | Adaptado |
| 61 | アルマー | `Armer` | **Armer** | Igual |
| 62 | ハーゲンＸ | `Hargen X` | **Hargen X** | Igual |
| 63 | ボワリン | `Bowarin` | **Bowarin** | Igual |
| 64 | メガトン | `Megaton` | **Megaton** | Igual |
| 65 | ボイルマン | `Boilman` | **Boilman** | Igual |
| 66 | ピロリン | `Pilorin` | **Pilorin** | Igual |
| 67 | ギガトン | `Gigaton` | **Gigaton** | Igual |
| 68 | アルマザウルス | `Armorsaurus` | **Armorsaurus** | Igual |
| 69 | ビートン | `Beeton` | **Beeton** | Igual |
| 70 | ムー | `Mu` | **Mu** | Igual |
| 71 | モスキッド | `Mothkid` | **Mothkid** | Igual |
| 72 | レッドスコーピー | `Red Scorpion` | **Red Scorpion** | Igual |
| 73 | ブルーシザー | `Blue Scissors` | **Blue Scissors** | Igual |
| 74 | ノミタン | `Little Flea` | **Little Flea** | Igual |
| 75 | ハイパーシザース | `Hyper Scissors` | **Hyper Scissors** | Igual |
| 76 | ハイパービートル | `Hyper Beetle` | **Hyper Beetle** | Igual |
| 77 | タマオヤジ | `Egg Pa` | **Egg Pa** | Igual |
| 78 | タマジイサン | `Egg Grandpa` | **Egg Grandpa** | Igual |
| 79 | ハテナン | `Hatenan` | **Hatenan** | Igual |
| 80 | サイクロプス | `Hitotsu-Me Giant` | **Hitotsu-Me Giant** | Igual |
| 81 | グレートパー | `The Great "Pa"` | **The Great "Pa"** | Igual |
| 82 | ビッグフット | `Big Foot` | **Big Foot** | Igual |
| 83 | はにゃちゃん | `Hanya-chan` | **Hanya-chan** | Igual |
| 84 | イエティ | `Yeti` | **Yeti** | Igual |
| 85 | ヘッドザッカー | `Head Sucker` | **Head Sucker** | Igual |
| 86 | ワイト | `Wight` | **Wight** | Igual |
| 87 | アルドラ | `Aludra` | **Aludra** | Igual |
| 88 | ツタンカーム | `Tutankhamun` | **Tutankhamun** | Igual |
| 89 | ドクラー | `The Skull` | **The Skull** | Igual |
| 90 | オロロン | `Ororon` | **Ororon** | Igual |
| 91 | ドラボン | `Drabomb` | **Drabomb** | Igual |
| 92 | ガーダードラゴン | `Guarder Dragon` | **Guarder Dragon** | Igual |
| 93 | ダークドラゴン | `Blackland Dragon` | **Blackland Fire Dragon** | Adaptado |
| 94 | Ｂ・Ｅ・Ｗドラゴン | `Blue-Eyes Dragon` | **Blue-Eyes White Dragon** | Adaptado |
| 95 | スライム | `Slime` | **Slime** | Igual |
| 96 | アイボール | `Eyeball` | **Eyeball** | Igual |
| 97 | アイアノイド | `Eyeronoid` | **Eyeronoid** | Igual |
| 98 | ラブチャン | `Love-chan` | **Love-chan** | Igual |
| 99 | タロリン | `Tarorin` | **Tarorin** | Igual |
| 100 | デモニス | `Demonis` | **Demonis** | Igual |
| 101 | スピナー | `Spinner` | **Spinner** | Igual |
| 102 | クッツー | `Shoey` | **Shoey** | Igual |
| 103 | ゾーク | `Zorc` | **Zorc** | Igual |
