# Nomes dos Monstros — Referência (`en.tsv` × Yugipedia)

> **Documento somente de referência.** Nenhuma alteração foi aplicada ao `en.tsv` ou ao código neste commit.

Este arquivo compara os nomes dos **103 monstros** atualmente presentes em [`en.tsv`](en.tsv) (colunas `monstro` do `YUUGI` e `nome de monstro (ETC)` do `ETC`) com os nomes de referência da página [List of Yu-Gi-Oh! Monster Capsule: Breed and Battle monsters](https://yugipedia.com/wiki/List_of_Yu-Gi-Oh!_Monster_Capsule:_Breed_and_Battle_monsters) (Yugipedia / Yu-Gi-Oh! Wiki).

## Resumo da comparação

- **Total de monstros:** 103
- **Nomes idênticos à referência (YUUGI + ETC):** 37
- **Nomes diferentes da referência:** 65
- **Entradas ausentes no bloco `nome de monstro (ETC)` de `en.tsv`:** 2 (#27 `etc:800B1E18` (`Zoydo M`), #90 `etc:800B2304` (`Ororon`))

## Observações técnicas para eventual atualização

1. **Limite de tamanho na tabela do `ETC` (`etc:800B1C10..`):** os registros têm passo fixo de `0x14` (**20 bytes**). Nomes da referência como `Blackland Fire Dragon` (21 caracteres), `Tortoiseshell Meowball` (22 caracteres) e `Blue-Eyes White Dragon` (23 caracteres) excedem 20 bytes se gravados *in-place* sem realocação de ponteiros ou compactação em células de 2 letras.
2. **Entradas ausentes no `ETC`:** `etc:800B1E18` (#27, `Zoydo M` / `Zoid "M"`) e `etc:800B2304` (#90, `Ororon`) não constam atualmente em `en.tsv`.
3. **Referências cruzadas em `perfil de monstro`:** as descrições em `etc:800AF1E8..` no próprio `en.tsv` mencionam os nomes da tradução atual (ex.: `Snip King`, `Happippy`, `Gamekotts`, `Skullpy`, `Peep Bomb`, `Gambo`). Caso os nomes da tabela sejam alterados para os da referência, será necessário revisar também esses perfis.

## Tabela completa (103 monstros)

| # | Japonês | Atual (`YUUGI` / `en.tsv`) | Atual (`ETC` / `en.tsv`) | Referência (Yugipedia / Wiki) | Status |
|---:|---|---|---|---|---|
| 1 | ラッキッキー | `Luckykee` | `Luckykee` | **Luckicky** | Diferente |
| 2 | チョッキング | `Snip King` | `Snip King` | **Crab King** | Diferente |
| 3 | ハッピッピー | `Happippy` | `Happippy` | **Hapippy** | Diferente |
| 4 | イカニンジャ | `Squid Ninja` | `Squid Ninja` | **Ninja Squid** | Diferente |
| 5 | ホーリーエルフ | `Mystical Elf` | `Mystical Elf` | **Mystical Elf** | Igual |
| 6 | シオマネキング | `Fiddler King` | `Fiddler King` | **Fiddler Crab King** | Diferente |
| 7 | ハンターホエール | `Hunter Whale` | `Hunter Whale` | **Hunter Whale** | Igual |
| 8 | マリナック | `Marinac` | `Marinac` | **Marinak** | Diferente |
| 9 | ヒトデマサ | `Starfish Masa` | `Starfish Masa` | **Mister Starfish** | Diferente |
| 10 | スウィータ | `Sweeta` | `Sweeta` | **Sweeter** | Diferente |
| 11 | ぴよボム | `Peep Bomb` | `Peep Bomb` | **Chick Bomb** | Diferente |
| 12 | メーロラ | `Melora` | `Melora` | **Melora** | Igual |
| 13 | ハンプダン | `Humpdan` | `Humpdan` | **Hampton** | Diferente |
| 14 | タイホーン | `Taihorn` | `Taihorn` | **Tyhone** | Diferente |
| 15 | ハットポッポ | `Hat Pigeon` | `Hat Pigeon` | **Hat Bobo** | Diferente |
| 16 | トッポー | `Toppo` | `Toppo` | **Toppo** | Igual |
| 17 | チュンチュン | `Chirpchirp` | `Chirpchirp` | **Chun-Chun** | Diferente |
| 18 | ピッピー | `Pippy` | `Pippy` | **Pippy** | Igual |
| 19 | スダレン | `Sudaren` | `Sudaren` | **Sudarren** | Diferente |
| 20 | トリガン | `Birdgun` | `Birdgun` | **Torigun** | Diferente |
| 21 | ビックロウ | `Big Crow` | `Big Crow` | **Beacrow** | Diferente |
| 22 | ピンカー | `Pinker` | `Pinker` | **Pinker** | Igual |
| 23 | ワイズマン | `Wiseman` | `Wiseman` | **Wiseman** | Igual |
| 24 | ソニックアイ | `Sonic Eye` | `Sonic Eye` | **Sonic Eye** | Igual |
| 25 | フラッシュアイ | `Flash Eye` | `Flash Eye` | **Flash Eye** | Igual |
| 26 | ガメコッツ | `Gamekotts` | `Gamekotts` | **Bone Turtle** | Diferente |
| 27 | ゾイド－Ｍ | `Zoydo M` | *(ausente: `etc:800B1E18`)* | **Zoid "M"** | Ausente no ETC / Nome diferente |
| 28 | どくろっぴ | `Skullpy` | `Skullpy` | **Skull Shell** | Diferente |
| 29 | レッドヘッド | `Red Head` | `Red Head` | **Red Head** | Igual |
| 30 | ダイナソーウイング | `Dinosaur Wing` | `Dinosaur Wing` | **Dinosaur Wing** | Igual |
| 31 | ガンボ | `Gambo` | `Gambo` | **Gumbo** | Diferente |
| 32 | ゾット | `Zott` | `Zott` | **Zott** | Igual |
| 33 | シマレオン | `Stripeleon` | `Stripeleon` | **Simaleon** | Diferente |
| 34 | ハシリトカゲ | `Runner Lizard` | `Runner Lizard` | **Runner Lizard** | Igual |
| 35 | カメタル | `Kametal` | `Kametal` | **Metal Turtle** | Diferente |
| 36 | コブラーダ | `Cobrada` | `Cobrada` | **Cobrada** | Igual |
| 37 | ブルーヘッド | `Blue Head` | `Blue Head` | **Blue Head** | Igual |
| 38 | カッパマン | `Kappaman` | `Kappaman` | **Kappa Man** | Diferente |
| 39 | ソーン | `Thorn` | `Thorn` | **Thorn** | Igual |
| 40 | バンブーマン | `Bambooman` | `Bambooman` | **Bamboo Man** | Diferente |
| 41 | マンドラゴン | `Mandragon` | `Mandragon` | **Mandragon** | Igual |
| 42 | キャロットラゴン | `Carrot Dragon` | `Carrot Dragon` | **Carrotragon** | Diferente |
| 43 | アイマウス | `Eyemouse` | `Eyemouse` | **Eye Mouth** | Diferente |
| 44 | ロリズリー | `Rollizzly` | `Rollizzly` | **Lolisly** | Diferente |
| 45 | フラワーマン | `Flowerman` | `Flowerman` | **Flower Man** | Diferente |
| 46 | ナメヨチコ | `Nameyochiko` | `Nameyochiko` | **Nameyochiko** | Igual |
| 47 | トライビーンズ | `Tri-Beans` | `Tri-Beans` | **Tribeans** | Diferente |
| 48 | スマイリー | `Smiley` | `Smiley` | **Smiley** | Igual |
| 49 | トラップラント | `Trap Plant` | `Trap Plant` | **Traplant** | Diferente |
| 50 | ヤッシー | `Yasshy` | `Yasshy` | **Palmey** | Diferente |
| 51 | スワピロー | `Swapillow` | `Swapillow` | **Swapiro** | Diferente |
| 52 | ロッキー | `Rocky` | `Rocky` | **Rocky** | Igual |
| 53 | ロップ | `Lop` | `Lop` | **Ropp** | Diferente |
| 54 | モグリン | `Moglin` | `Moglin` | **Mogley** | Diferente |
| 55 | ノーミソスライム | `Brain Slime` | `Brain Slime` | **Brain Slime** | Igual |
| 56 | ナマハーゲン | `Namahagen` | `Namahagen` | **Nama Hargen** | Diferente |
| 57 | ニャンタマ | `Nyantama` | `Nyantama` | **Meowball** | Diferente |
| 58 | バッティー | `Batty` | `Batty` | **Batty** | Igual |
| 59 | ミミー | `Mimi` | `Mimi` | **Mimmy** | Diferente |
| 60 | ミケニャンタマ | `Calico Nyantama` | `Calico Nyantama` | **Tortoiseshell Meowball** | Diferente |
| 61 | アルマー | `Armer` | `Armer` | **Armer** | Igual |
| 62 | ハーゲンＸ | `Hagen X` | `Hagen X` | **Hargen X** | Diferente |
| 63 | ボワリン | `Powarin` | `Powarin` | **Bowarin** | Diferente |
| 64 | メガトン | `Megaton` | `Megaton` | **Megaton** | Igual |
| 65 | ボイルマン | `Boilman` | `Boilman` | **Boilman** | Igual |
| 66 | ピロリン | `Pirorin` | `Pirorin` | **Pilorin** | Diferente |
| 67 | ギガトン | `Gigaton` | `Gigaton` | **Gigaton** | Igual |
| 68 | アルマザウルス | `Armasaurus` | `Armasaurus` | **Armorsaurus** | Diferente |
| 69 | ビートン | `Beeton` | `Beeton` | **Beeton** | Igual |
| 70 | ムー | `Mu` | `Mu` | **Mu** | Igual |
| 71 | モスキッド | `Mosquid` | `Mosquid` | **Mothkid** | Diferente |
| 72 | レッドスコーピー | `Red Scorpy` | `Red Scorpy` | **Red Scorpion** | Diferente |
| 73 | ブルーシザー | `Blue Scissor` | `Blue Scissor` | **Blue Scissors** | Diferente |
| 74 | ノミタン | `Fleatan` | `Fleatan` | **Little Flea** | Diferente |
| 75 | ハイパーシザース | `Hyper Scissors` | `Hyper Scissors` | **Hyper Scissors** | Igual |
| 76 | ハイパービートル | `Hyper Beetle` | `Hyper Beetle` | **Hyper Beetle** | Igual |
| 77 | タマオヤジ | `Tama Dad` | `Tama Dad` | **Egg Pa** | Diferente |
| 78 | タマジイサン | `Tama Gramps` | `Tama Gramps` | **Egg Grandpa** | Diferente |
| 79 | ハテナン | `Questy` | `Questy` | **Hatenan** | Diferente |
| 80 | サイクロプス | `Cyclops` | `Cyclops` | **Hitotsu-Me Giant** | Diferente |
| 81 | グレートパー | `Great Paper` | `Great Paper` | **The Great "Pa"** | Diferente |
| 82 | ビッグフット | `Bigfoot` | `Bigfoot` | **Big Foot** | Diferente |
| 83 | はにゃちゃん | `Hanyachan` | `Hanyachan` | **Hanya-chan** | Diferente |
| 84 | イエティ | `Yeti` | `Yeti` | **Yeti** | Igual |
| 85 | ヘッドザッカー | `Headzacker` | `Headzacker` | **Head Sucker** | Diferente |
| 86 | ワイト | `Skull Servant` | `Skull Servant` | **Wight** | Diferente |
| 87 | アルドラ | `Aldora` | `Aldora` | **Aludra** | Diferente |
| 88 | ツタンカーム | `Tutankham` | `Tutankham` | **Tutankhamun** | Diferente |
| 89 | ドクラー | `Dokular` | `Dokular` | **The Skull** | Diferente |
| 90 | オロロン | `Ororon` | *(ausente: `etc:800B2304`)* | **Ororon** | Ausente no ETC |
| 91 | ドラボン | `Drabon` | `Drabon` | **Drabomb** | Diferente |
| 92 | ガーダードラゴン | `Guard Dragon` | `Guard Dragon` | **Guarder Dragon** | Diferente |
| 93 | ダークドラゴン | `Dark Dragon` | `Dark Dragon` | **Blackland Fire Dragon** | Diferente |
| 94 | Ｂ・Ｅ・Ｗドラゴン | `Blue-Eyes Dragon` | `Blue-Eyes Dragon` | **Blue-Eyes White Dragon** | Diferente |
| 95 | スライム | `Slime` | `Slime` | **Slime** | Igual |
| 96 | アイボール | `Eyeball` | `Eyeball` | **Eyeball** | Igual |
| 97 | アイアノイド | `Ironoid` | `Ironoid` | **Eyeronoid** | Diferente |
| 98 | ラブチャン | `Lovey` | `Lovey` | **Love-chan** | Diferente |
| 99 | タロリン | `Tarorin` | `Tarorin` | **Tarorin** | Igual |
| 100 | デモニス | `Demonis` | `Demonis` | **Demonis** | Igual |
| 101 | スピナー | `Spinner` | `Spinner` | **Spinner** | Igual |
| 102 | クッツー | `Kuttsu` | `Kuttsu` | **Shoey** | Diferente |
| 103 | ゾーク | `Zorc` | `Zorc` | **Zorc** | Igual |
