# Warrior Dragon — port para Windows

[English](README.md) · **Português**

O RPG **Warrior Dragon**, (c) Lumental 2000, rodando em computadores atuais a
partir do código-fonte original. **Gratuito: se você pagou por ele, foi vítima
de golpe.**

**Versões para Linux e macOS estão planejadas para o futuro.** Por enquanto, só
Windows.

## Baixar

Pegue o zip em [Releases](../../releases), extraia a pasta e abra o
`wdragon.exe`. O programa não tem assinatura digital: se o Windows avisar,
escolha **Mais informações** e **Executar assim mesmo**.

## Compilar

1. Instale o Visual C++ Build Tools (2022 ou mais novo).
2. Rode `build.bat`. O jogo é `build\wdragon.exe`; `build\launcher.exe` escolhe
   os mods e as opções antes de abrir.

## Jogar

| Ação | Teclado | Controle (padrão Xbox) |
|---|---|---|
| Andar e escolher | Setas, WASD, teclado numérico | direcional ou analógico |
| Confirmar, falar, abrir menu | Ctrl, Enter, Espaço, Z, E | A, X, Start |
| Cancelar | Shift, Esc, X, Backspace | B, Y, Back |

`F1` opções, `F5` proporção, `F6` widescreen ou 4:3, `F7` filtro de tela,
`Alt+Enter` tela cheia.

Para sair, escolha **Sair** na tela inicial; durante o jogo, o menu de pausa tem
**Menu principal**, que leva até ela. O jogo não salva sozinho.

Os saves ficam na pasta do jogo; nada é gravado fora dela.

Há três arquivos, um por jogador, com nome de até 12 letras e 5 diários cada um.
Cada arquivo pode ser continuado, recomeçado, renomeado ou apagado.

## O que o port acrescenta

O jogo é o mesmo de 2000. O que há de novo pode ser ajustado nas opções:

- **Vídeo:** janela ou tela cheia, resolução, widescreen até 32:9, filtros
  (nítido, bloom, linhas de varredura, TV de tubo, monitor, LCD) e clima
  (desligado por padrão).
- **Jogabilidade:** velocidade do jogo e do texto, pausa em segundo plano.
- **Acessibilidade:** daltonismo, menos flashes e tremores, fontes (original,
  tipo 2, OpenDyslexic, Arial) e cor das caixas de texto.
- **Idiomas:** inglês e português.
- Descrição dos itens nas lojas, capítulo e data em cada save, Ctrl e Esc nos
  menus, opção de carregar o save ao morrer.

## Mods

Cada mod é uma subpasta de `mods\`, ao lado do executável. Para ver os nomes e
ter os originais como modelo:

```powershell
.\build\wdragon.exe -w --export
```

Copie de `build\export\` para `mods\meu-mod\` só o que for mudar.

- **Imagens** (`png`, `bmp`, `jpg`, `gif`, `tif`): mesmo tamanho da original.
- **Músicas** (`music_*`) e **efeitos** (`sfx_*`): `wav`, `mp3`, `ogg`, `flac`,
  `m4a`, `wma`; músicas também em `s3m`.
- **Mapas:** edite no [Tiled](https://www.mapeditor.org), sem mudar o tamanho,
  salvando as camadas em CSV.
- **Traduções:** arquivos UTF-8 em `lang\`.

`mods.log` diz o que foi carregado.

## Organização

- `src\` — código original, com as mudanças marcadas por `// port:`.
- `platform\` — código novo de vídeo, som, entrada, menus, tradução e mods.
- `data\` — dados originais do jogo.

Limitações atuais: só Windows, 32 bits (x86).

## Licença e créditos

Sem fins comerciais: veja [LICENCA.md](LICENCA.md) e [CREDITOS.md](CREDITOS.md).
