<div align="center">
<img width="933" height="105" alt="logo" src="https://github.com/user-attachments/assets/60fed85c-87a8-4cd5-bec4-29f2ad8ab187" />

# Silent Hill 3 ARM64 — Game Stick X10

<img width="1245" height="791" alt="Screenshot_1" src="https://github.com/user-attachments/assets/ae578e19-ca3f-4d68-84d7-0aad5beae698" />

<img width="1426" height="752" alt="Screenshot_3" src="https://github.com/user-attachments/assets/e2390b12-cfb0-46a2-bcf8-0c0d0c7d573f" />
</div>



Port do PC de *Silent Hill 3* baseado no `sh3-nx-0.06` ```https://github.com/cutarev/sh3-nx ```, com o jogo x86 **recompilado estaticamente para C** e depois compilado para AArch64. Usa SDL2 e OpenGL ES 3.2 no Mali-G31. **Não é emulador, Wine nem tradução JIT.**

## Estado e recursos

- gameplay, HUD, menus, Save/Load e interfaces interativas funcionais;
- puzzle dos livros e keypad com o cursor corrigido e validado no X10;
- Direct3D 8 sobre OpenGL ES, DirectInput/DirectSound e Win32 sobre SDL2;
- texturas P8 com paleta e alpha, readbacks e render targets compatíveis com o Mali-G31;
- apresentação por quad, orientação vertical e cores RGBA/BGRA corrigidas;
- diagnóstico opcional e direcionado de texturas, vértices e draws;
- widescreen e área 4:3 para menus;
- cache de programas GLSL em `sh3-progs.bin`.

Limitações conhecidas: os FMVs continuam sem reprodução pelo caminho DirectShow; o launcher customizado é ignorado no X10; o dispositivo exige glibc até 2.36.

## O que não acompanha o projeto

Não incluímos `sh3.exe`, `data/`, saves, binários compilados nem o sysroot do X10. Cada usuário deve fornecer sua própria cópia do jogo e, para cross-compilar, seu próprio sysroot ARM64.

O executável PC suportado é exatamente:

```text
Tamanho: 3338240 bytes
SHA-1: aa2aca6dba19bf510c9c2e92eefdc15e98266581
```

## Preparar o código recompilado

Instale Python 3 com `venv`, CMake 3.20+, Ninja e um compilador C. Depois:

```sh
./scripts/prepare.sh /caminho/para/sh3.exe
```

Também é aceito o diretório que contém `sh3.exe`. O script verifica o executável, cria `.venv/` dentro do projeto, instala as dependências Python e gera `src/recomp/gen/`.

**O C gerado não é publicado nem deve ser editado.** Para regenerá-lo depois de alterar o lifter ou os patches:

```sh
SH3_FORCE_REGEN=1 ./scripts/prepare.sh /caminho/para/sh3.exe
```

## Build nativo para diagnóstico

Requer compilador C e arquivos de desenvolvimento do SDL2:

```sh
./scripts/build-native.sh
build/native/sh3 /caminho/da/instalacao/sh3
```

O diretório do jogo precisa conter `sh3.exe` e `data/`. O resultado visual pode variar com o driver OpenGL do computador.

## Build ARM64 para o X10

Requer `aarch64-linux-gnu-gcc-13`, binutils AArch64 e um sysroot compatível com o X10:

```sh
X10_SYSROOT=/caminho/do/sysroot-x10 ./build-arm64.sh
```

Resultado: `build/arm64/sh3`. Para gerar também uma versão compactada:

```sh
STRIP=1 X10_SYSROOT=/caminho/do/sysroot-x10 ./build-arm64.sh
```

Isso cria `build/arm64/sh3-stripped`. O build rejeita referências a glibc superior a 2.36. Consulte `docs/BUILD.md` para variáveis e dependências.

## Instalar no X10

Coloque o novo binário junto de `sh3.exe` e `data/`, sem sobrescrever seu backup, e execute:

```sh
chmod +x sh3-arm64
./sh3-arm64
```
<img width="849" height="460" alt="Screenshot_2" src="https://github.com/user-attachments/assets/51316297-cc4f-4e83-80c2-573e16c38c25" />


Também é possível passar o diretório do jogo como primeiro argumento. Configuração, logs e checklist visual estão em `docs/X10.md`.

## Estrutura

```text
src/d3d8/          Direct3D 8, recursos, shaders, apresentação e debug
src/game/          patches específicos do SH3 e widescreen
src/runtime/       memória guest, threads, loader PE e runtime
src/win32/         Win32, DirectInput e DirectSound
src/recomp/gen/    C gerado localmente; não versionado
third_party/       xboxrecomp e respectivas licenças
tools/             patches, disassembly e geração do C recompilado
scripts/           preparação e build nativo
assets/            recursos do launcher original sh3-nx
docs/              arquitetura, build, rendering e uso no X10
```

## Para outros desenvolvedores e agentes de IA

Comece por **`AGENTS.md`**. Ele contém o mapa do código, invariantes de rendering, fluxos seguros de alteração, ferramentas de diagnóstico e checklist de regressão.

Documentação:

| Arquivo | Conteúdo |
|---|---|
| `docs/ARCHITECTURE.md` | recompilação, runtime, D3D/GLES e apresentação |
| `docs/BUILD.md` | preparação, builds, sysroot e regeneração |
| `docs/RENDERING.md` | cores, P8, RHW, depth/clipping e correção do cursor |
| `docs/X10.md` | instalação, configuração, logs e testes |
| `CHANGELOG.md` | alterações deste port |
| `NOTICE.md` | atribuições, limites de licença e dados não distribuídos |
| `docs/UPSTREAM-sh3-nx.md` | README original do projeto de referência |

## Licença

As alterações novas deste port são oferecidas sob MIT, conforme `LICENSES/MIT-Modifications.txt`. Essa licença **não substitui nem relicencia** o `sh3-nx`, o jogo ou componentes de terceiros. O `sh3-nx` original não declarava uma licença geral; seus avisos e os demais componentes permanecem separados em `NOTICE.md` e `third_party/`.
