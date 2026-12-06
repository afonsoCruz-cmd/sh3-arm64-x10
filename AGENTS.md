# AGENTS.md — guia para desenvolvedores e agentes de IA

## 1. Objetivo do repositório

Este projeto porta o PC de *Silent Hill 3* para Linux ARM64 no Game Stick X10 usando recompilação estática x86→C→AArch64, SDL2 e OpenGL ES 3.2. Também existe um build nativo para diagnóstico. Não use emulador ou Wine como substituto da arquitetura existente.

Estado de referência: cursor dos puzzles validado no Mali-G31, cores P8 corrigidas, render targets/readbacks funcionais e build compatível com glibc 2.36.

## 2. Regras essenciais

1. Faça alterações pequenas, motivadas por evidência, e preserve uma versão funcional.
2. **Não edite `src/recomp/gen/`**. Ele é gerado por `tools/regen.sh` e não é versionado.
3. Não adicione `sh3.exe`, `data/`, saves, sysroot, builds ou logs ao repositório.
4. Não modifique assets originais para contornar defeitos de runtime.
5. Não aplique swizzle, inversão Y, alpha ou alterações de estado globalmente para corrigir um único recurso.
6. Não apague `sh3-progs.bin` automaticamente: ele guarda programas/estados de shader, não pixels.
7. Não transforme warnings em mudanças mecânicas de casts/ponteiros guest sem provar um caminho inválido.
8. Preserve licenças e `NOTICE.md`; MIT cobre somente as alterações novas, não o upstream ou o jogo.
9. Não execute mutações Git, instalação global de pacotes ou escrita fora do projeto sem solicitação explícita.
10. Atualize a documentação quando mudar arquitetura, build, variáveis, fluxos ou invariantes descritos aqui.

## 3. Preparação obrigatória após o clone

O C recompilado não acompanha o repositório. Antes de compilar:

```sh
./scripts/prepare.sh /caminho/para/sh3.exe
```

O executável precisa ter 3.338.240 bytes e SHA-1 `aa2aca6dba19bf510c9c2e92eefdc15e98266581`. O preparo cria `.venv/` e `src/recomp/gen/` localmente.

Builds:

```sh
./scripts/build-native.sh
X10_SYSROOT=/caminho/do/sysroot ./build-arm64.sh
STRIP=1 X10_SYSROOT=/caminho/do/sysroot ./build-arm64.sh
```

Regeneração quando o lifter/análise/patches mudarem:

```sh
SH3_FORCE_REGEN=1 ./scripts/prepare.sh /caminho/para/sh3.exe
```

## 4. Mapa do código

| Objetivo | Local |
|---|---|
| Render states, FVF, VBOs, draw calls, viewport, `Present` | `src/d3d8/d3d8.c` |
| Texturas, P8, paletas, surfaces, FBOs e readbacks | `src/d3d8/d3d8_res.c` |
| Fixed-function, bytecode VS/PS e cache GLSL | `src/d3d8/d3d8_shader.c` |
| Entry points GL e extensões | `src/d3d8/gl.c`, `gl.h` |
| Diagnóstico opt-in do cursor | `src/d3d8/d3d8_cursor_debug.c` |
| Patches SH3/widescreen e implementações manuais | `src/game/sh3.c` |
| Loader PE, memória guest, heap, dispatch e threads | `src/runtime/` |
| DirectInput, DirectSound e Win32 | `src/win32/` |
| Patches de executable e geração | `tools/` |
| Preparação e build nativo | `scripts/` |
| Build ARM64 e sysroot | `build-arm64.sh`, `toolchain-aarch64.cmake` |

`src/recomp/gen/` é evidência útil para leitura, nunca destino de patch.

## 5. Invariantes que não devem regredir

### Cores e texturas

- `D3DCOLOR`: `0xAARRGGBB`, guest `[B,G,R,A]`, uma única conversão `.bgra` no shader;
- `PALETTEENTRY`: `[R,G,B,A]`; `peFlags` é alpha no D3D8;
- texturas A8/X8R8G8B8: swap somente na fronteira guest BGRA ↔ GPU RGBA;
- P8 usa a paleta atual e reexpande quando índice/versão muda;
- `Present` apenas amostra RGBA com inversão de V, sem swap global;
- readbacks fazem a conversão inversa somente na fronteira.

### RHW e profundidade

- sprites RHW devem limitar `aPos.z` a `[0,1]` no vertex shader antes da conversão de profundidade;
- `GL_DEPTH_TEST` desligado não impede clipping de vértices;
- `GL_DEPTH_CLAMP` não é suportado como solução no Mali-G31 e causava `GL_INVALID_ENUM`;
- não altere o caminho 3D normal ao corrigir RHW.

### Renderização e estado

- uploads GL ocorrem lazy no thread de renderização usando cópias guest;
- render targets e depth usam armazenamento imutável quando exigido pelo driver;
- não altere state blocks sem um trace que prove sua participação;
- erros GL devem ser medidos no ponto de setup/draw, não apenas depois do `Present`.

## 6. Fluxo recomendado de alteração

1. Reproduza e registre o caso, resolução, driver e binário.
2. Identifique se o defeito está no guest, asset, upload, shader, estado, geometria, render target ou apresentação.
3. Compare com o upstream antes de atribuir o problema ao X10.
4. Instrumente apenas o recurso/draw candidato; evite logs globais por frame.
5. Teste uma hipótese por vez e reverta experimentos de diagnóstico antes do patch final.
6. Implemente o menor patch no componente correto.
7. Recompile e teste o caso afetado e os caminhos vizinhos.
8. Atualize `CHANGELOG.md` e a documentação afetada.

Para defeitos visuais, dumps antes/depois do draw distinguem “não desenhou” de “foi sobrescrito”. Um quad magenta opaco somente no draw candidato separa problema de geometria de problema de fragmento.

## 7. Diagnóstico disponível

```sh
SH3_TRACE=1 ./sh3-arm64
SH3_STATS=1 ./sh3-arm64
SH3_SHOT=/caminho/dos/frames SH3_SHOT_EVERY=30 ./sh3-arm64
SH3_CURSOR_DEBUG=1 SH3_CURSOR_DUMP=/caminho/dos/dumps ./sh3-arm64
```

`SH3_CURSOR_*` filtra o atlas P8 128×128 e FVF `0x144`, registrando paleta, alpha, hashes, estado, vértices e erros GL. O modo é opcional e deve permanecer inerte quando ausente.

## 8. Regressão mínima

Conforme o componente alterado:

- livros e keypad: cursor, navegação e confirmação;
- aviso inicial e Save/Load: cores e alpha P8;
- título, options, pause, inventory e HUD;
- picked-up item e outros indicadores de seleção;
- fades, front buffer, readbacks e transições;
- gameplay 3D, cabelo e transparências;
- 1280×720 e 640×480 para mudanças de coordenadas;
- arquitetura, glibc ≤2.36 e versão unstripped para debug.

Não declare regressão completa sem executar os testes relevantes.

## 9. Candidatos conhecidos, não defeitos confirmados para o cursor

- O fallback diffuse/specular em `ffp_vs()` tem argumentos condicionais ignorados pela string sem `%s`; isso afeta vértices sem esses atributos, não o cursor `0x144`.
- Formatos de 16 bits com `GL_BGRA`/`..._REV` precisam de validação separada no driver.
- `v5/v6` usam swizzle por registrador; confirme o tipo antes de alterar.
- `SetGammaRamp` é no-op e não deve ser confundido com inversão de canais.

Trate esses pontos como investigações independentes, com novos testes e sem misturar patches.

## 10. Critério de conclusão

Uma mudança está pronta quando: a causa está identificada, o patch é mínimo, o build correspondente conclui, o caso afetado foi testado, os caminhos vizinhos não regrediram, licenças continuam preservadas e a documentação reflete o comportamento atual.
