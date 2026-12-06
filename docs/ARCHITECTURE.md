# Arquitetura

## 1. Modelo de execução

O port não executa instruções x86 em runtime. O fluxo é:

```text
sh3.exe PC x86
  → patches verificados
  → container XBE intermediário
  → análise/disassembly e convenções de chamada
  → funções C e tabelas de dispatch
  → compilador C
  → executável nativo ARM64 ou build nativo de diagnóstico
```

O `sh3.exe` também é carregado em seus endereços guest originais para fornecer headers, seções e dados. As chamadas ao Windows e ao Direct3D são redirecionadas para implementações host.

## 2. Preparação e geração

`scripts/prepare.sh` valida o executável e cria um ambiente Python isolado. `tools/regen.sh` coordena:

1. `tools/patch_exe.py`: patches de widescreen com bytes esperados;
2. `tools/pe2xbe.py`: XBE intermediário e imports;
3. disassembly em duas passagens, incluindo funções referenciadas por dados;
4. reparo de limites e identificação de funções/ABI;
5. `tools.recomp`: geração de `src/recomp/gen/`.

Não edite o C gerado. Alterações duradouras pertencem ao lifter, aos patches ou às implementações manuais.

## 3. Runtime guest/host

`src/runtime/` mantém:

- registradores x86 e memória guest de 32 bits;
- stack, TLS, x87 e threads guest;
- heap e conversão `GPTR`/`GVA`;
- loader PE, Import Address Table e bridges host;
- dispatch de funções recompiladas.

O host usa ponteiros de 64 bits sem alterar os endereços de 32 bits esperados pelo jogo. Imports necessários sem implementação são erros, não stubs silenciosos.

## 4. Threads e afinidade

O runtime executa a thread principal e outras threads guest com stacks controladas. Recursos D3D podem ser criados em uma thread e utilizados em outra. Por isso, cada recurso mantém uma cópia guest e o trabalho GL ocorre lazy no thread de renderização. `cores=1` em `sh3.ini` é uma opção de diagnóstico de concorrência/áudio.

## 5. Direct3D 8 sobre GLES

### `src/d3d8/d3d8.c`

Objetos D3D/device, contexto SDL/GLES, render states, transforms, state blocks, buffers, draw calls, viewport e `Present`.

### `src/d3d8/d3d8_res.c`

Texturas, surfaces, paletas, buffers, formatos, uploads lazy, render targets, depth, FBOs e readbacks. A cópia guest permanece disponível para locks do jogo.

### `src/d3d8/d3d8_shader.c`

Fixed-function convertido em GLSL e tradução de `vs_1_1`/`ps_1_x`. Os programas são indexados pelo estado que altera o shader. O cache `sh3-progs.bin` guarda registros para warmup, não pixels de textura.

### `src/d3d8/gl.c` e `gl.h`

Entry points carregados por `SDL_GL_GetProcAddress`, evitando dependência direta de libGL. Extensões indisponíveis não devem ser chamadas como se fossem GLES core.

### `src/d3d8/d3d8_cursor_debug.c`

Diagnóstico opt-in para o atlas P8 128×128 do cursor. Permanece inerte sem as variáveis documentadas em `docs/X10.md`.

## 6. Apresentação

O backbuffer é uma textura RGBA. `Present` desenha um quad em tela cheia com aspect ratio/letterbox e inversão somente da coordenada V de amostragem. Isso evita limitações de `glBlitFramebuffer` no Mali-G31. Não há conversão global R↔B no `Present`.

## 7. Entrada, áudio e Win32

- `src/win32/dinput.c`: SDL_GameController/teclado para DirectInput;
- `src/win32/dsound.c`: DirectSound e mixer em software com SDL audio;
- `kernel32.c`, `user32.c`: arquivos, caminhos, memória, threads, mensagens, registry e tempo no escopo usado pelo jogo.

## 8. Inicialização no X10

O caminho atual chama `rt_game_setup()` e entra no jogo diretamente. O launcher do `sh3-nx` continua no código, mas não é usado nessa inicialização.

## 9. Correcções que definem invariantes

- uploads P8 preservam `PALETTEENTRY=[R,G,B,A]`; não aplicam swap global;
- vértices `D3DCOLOR` recebem uma única conversão `.bgra` no shader;
- readbacks fazem GPU RGBA ↔ guest BGRA somente nas fronteiras necessárias;
- vértices RHW têm Z limitado a `[0,1]` no shader antes da conversão de profundidade;
- `GL_DEPTH_CLAMP` não é requisito e não deve ser reintroduzido como solução para o cursor.

Detalhes em `docs/RENDERING.md` e `AGENTS.md`.
