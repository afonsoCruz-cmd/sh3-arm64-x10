# Build e preparação

## 1. Dependências comuns

- Linux, Python 3 com `venv`, CMake 3.20+ e Ninja;
- compilador C e SDL2 com headers para build nativo;
- acesso à internet somente para instalar os pacotes de `requirements.txt` no `.venv` local;
- `sh3.exe` próprio, no tamanho/hash indicados no README.

Nenhum pacote Python é instalado globalmente.

## 2. Gerar o código recompilado

```sh
./scripts/prepare.sh /caminho/para/sh3.exe
```

Também funciona com o diretório do jogo. O script:

1. confirma tamanho e SHA-1;
2. copia o executável para `game/sh3.exe`, ignorado pelo Git;
3. cria `.venv/` e instala as dependências;
4. executa `tools/regen.sh` para criar `src/recomp/gen/`.

Se o C já existir, a preparação não o regenera por padrão. Use `SH3_FORCE_REGEN=1` quando mudar o lifter, os dados de análise ou `tools/patch_exe.py`.

Variáveis opcionais:

```sh
PYTHON=python3 SH3_VENV=/caminho/do/.venv ./scripts/prepare.sh /caminho/do/jogo
```

## 3. Build nativo

```sh
./scripts/build-native.sh
build/native/sh3 /caminho/da/instalacao/sh3
```

Opções:

```sh
JOBS=4 BUILD_TYPE=Debug BUILD_DIR=/tmp/sh3-native ./scripts/build-native.sh
```

O build nativo é útil para instrumentação e GDB. Diferenças de driver podem alterar o resultado visual; a referência final do port é o Mali-G31/GLES 3.2.

## 4. Build ARM64

Dependências adicionais:

- `aarch64-linux-gnu-gcc-13` e `aarch64-linux-gnu-g++-13`;
- binutils AArch64;
- sysroot do X10 com glibc 2.36, SDL2 e EGL/GLES;
- `file` e `readelf` para as verificações do script.

Execução:

```sh
X10_SYSROOT=/caminho/do/sysroot-x10 ./build-arm64.sh
```

Personalização:

```sh
JOBS=4 BUILD_TYPE=Release BUILD_DIR=/tmp/sh3-arm64 \
X10_SYSROOT=/caminho/do/sysroot-x10 ./build-arm64.sh
```

Strip opcional:

```sh
STRIP=1 X10_SYSROOT=/caminho/do/sysroot-x10 ./build-arm64.sh
```

Saídas:

```text
build/arm64/sh3
build/arm64/sh3-stripped  # somente com STRIP=1
```

O script verifica arquitetura com `file` e rejeita referências a glibc superior a 2.36. A versão validada do port exige no máximo glibc 2.34.

## 5. Quando regenerar

| Alteração | Ação |
|---|---|
| `src/d3d8`, `src/runtime`, `src/win32`, build ou docs | somente recompilar |
| `src/game/sh3.c` sem alterar exclusões manuais | normalmente recompilar; regenerar se o mapa manual mudar |
| `tools/patch_exe.py`, lifter, análise ou seeds | `SH3_FORCE_REGEN=1 ./scripts/prepare.sh ...` |
| somente texturas, paletas ou shaders runtime | não apagar `sh3-progs.bin` automaticamente |

Não faça alterações duradouras somente em `src/recomp/gen/`.

## 6. Problemas esperados

### `Generated code is missing`

Execute `scripts/prepare.sh` antes do build.

### `X10 sysroot not found`

Forneça `X10_SYSROOT` apontando para a raiz que contém `usr/include` e as bibliotecas ARM64. O sysroot não é redistribuído neste pacote.

### Dependências Python

Recreate somente o ambiente local:

```sh
rm -rf .venv
./scripts/prepare.sh /caminho/para/sh3.exe
```

Faça isso em sua própria cópia, preservando qualquer alteração local fora do ambiente.

## 7. Checklist pós-build

- executável correto para a arquitetura desejada;
- `sh3.exe` e `data/` ao lado do binário de execução;
- versão unstripped preservada para diagnóstico;
- caso alterado testado no dispositivo;
- aviso, menus, Save/Load, HUD e interfaces vizinhas revisados;
- nenhuma dependência acima de glibc 2.36 no X10.
