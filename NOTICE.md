# Avisos, atribuições e escopo de licença

## Silent Hill 3 e dados do jogo

Silent Hill é marca da Konami. Este é um projeto não oficial, sem afiliação ou endosso da Konami ou da Team Silent.

Nenhum `sh3.exe`, diretório `data/`, save, textura do jogo ou binário compilado é distribuído neste pacote. Cada usuário deve fornecer sua própria cópia legal da versão PC suportada. O código C recompilado do executável também não é publicado; ele é gerado localmente a partir do jogo do usuário.

## sh3-nx

Este port é baseado em `sh3-nx-0.06`, de `cutarev`:

- https://github.com/cutarev/sh3-nx

O README original é preservado em `docs/UPSTREAM-sh3-nx.md`. O projeto original não apresentava uma licença geral declarada quando esta árvore foi preparada. A licença MIT das alterações novas **não relicencia nem concede direitos adicionais sobre o código upstream**.

## xboxrecomp

A árvore inclui `third_party/xboxrecomp`, de `sp00nznet`:

- https://github.com/sp00nznet/xboxrecomp

Seu código principal é MIT. O arquivo `third_party/xboxrecomp/LICENSE` e os avisos em `third_party/xboxrecomp/NOTICE` e `third_party/xboxrecomp/LICENSES/` permanecem com o componente. Algumas partes possuem outras licenças, incluindo LGPL-2.1-or-later, e continuam sob seus termos originais.

## WidescreenFixesPack

Os patches de widescreen são baseados em `SilentHill3.WidescreenFix`, de ThirteenAG/WidescreenFixesPack:

- https://github.com/ThirteenAG/WidescreenFixesPack

A identificação dos pontos patchados e os créditos permanecem em `src/game/sh3.c` e `tools/patch_exe.py`.

## Outras referências

- `sh2-nx`, de `cutarev`, como referência de runtime e controles;
- SDL2, OpenGL/OpenGL ES e Mesa/devkitPro como plataformas de execução/build;
- `sh3redux` e suas discussões públicas sobre formatos de textura como referência de pesquisa;
- Capstone, Unicorn, Pillow e pytest apenas como dependências de ferramentas, instaladas no ambiente virtual local.

Esses projetos permanecem sob suas respectivas licenças. Nenhuma biblioteca do sysroot do X10 é redistribuída neste pacote.

## Alterações novas deste port

Os novos arquivos e modificações específicas deste port são oferecidos sob `LICENSES/MIT-Modifications.txt`, na medida dos direitos dos respectivos autores. Essa licença não se aplica ao jogo, ao `sh3-nx`, ao `xboxrecomp` ou a qualquer componente que possua sua própria licença.

Ao repassar o projeto, preserve este arquivo, os avisos upstream e a distinção entre as licenças.
