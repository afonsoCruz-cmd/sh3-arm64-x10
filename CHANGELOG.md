# Changelog

## Publicação ARM64/X10 — 2026-12-02

### Cursor e profundidade RHW

- corrige a ausência da seta no puzzle dos livros de Shakespeare e no keypad;
- limita Z de vértices RHW ao intervalo D3D `[0,1]` antes da conversão para NDC;
- remove a dependência de `GL_DEPTH_CLAMP`, rejeitado pelo Mali-G31 com `GL_INVALID_ENUM`;
- preserva textura, alpha, cores, render targets e apresentação;
- inclui diagnóstico opcional de paleta, upload, estado, vértices e erros GL.

### Texturas e cores

- preserva `PALETTEENTRY=[R,G,B,A]` e o alpha das texturas P8;
- mantém fallback opaco apenas quando nenhuma entrada da paleta define alpha;
- reexpande P8 quando a paleta ou sua versão muda;
- converte A8/X8R8G8B8 entre guest BGRA e GPU RGBA somente nas fronteiras necessárias;
- mantém vértices `D3DCOLOR` com uma única conversão `.bgra`;
- remove qualquer swap global de canais no `Present`.

### GLES e apresentação

- usa armazenamento imutável para texturas/render targets quando exigido pelo Mali-G31;
- apresenta o backbuffer por quad com letterbox e inversão somente de V;
- mantém readbacks compatíveis com GLES e com a convenção guest;
- preserva cache de programas GLSL e build com símbolos para diagnóstico.

### Projeto e documentação

- adiciona preparação reproduzível do C recompilado a partir do `sh3.exe` do usuário;
- adiciona builds nativo e ARM64 com verificação de glibc;
- adiciona `AGENTS.md`, arquitetura, rendering, build e instruções do X10;
- publica somente fonte/documentação, sem jogo, saves, sysroot ou binários;
- documenta MIT somente para as alterações novas, mantendo avisos upstream separados.
