# Rendering, cores e o defeito do cursor

## 1. Convenção geral

O pipeline interno do GLES é RGBA. BGRA aparece principalmente na memória guest do Direct3D, não como formato universal.

| Tipo | Representação |
|---|---|
| `D3DCOLOR` | inteiro `0xAARRGGBB`; bytes guest `[B,G,R,A]` |
| `A8R8G8B8/X8R8G8B8` | bytes guest `[B,G,R,A]` |
| `PALETTEENTRY` | `[R,G,B,flags]`, com flags usado como alpha no D3D8 |
| `D3DCOLORVALUE` | floats RGBA |
| GL `GL_RGBA` | bytes `[R,G,B,A]` |

Não existe swap R↔B global no `Present`.

## 2. Fronteiras de conversão

- vértices `D3DCOLOR`: bytes lidos sem reordenação e uma única operação `.bgra` no vertex shader;
- texturas A8/X8R8G8B8: conversão CPU guest BGRA → GPU RGBA antes do upload;
- P8: cada índice é expandido pela paleta atual sem swap adicional;
- readbacks: GPU RGBA → guest BGRA, com operação inversa ao reenviar;
- `Present`: amostra o backbuffer com inversão somente de V.

Uma alteração global de swizzle quebraria essas fronteiras. Primeiro identifique o recurso e o formato afetado.

## 3. P8 e alpha

`dev_SetPaletteEntries` preserva os 1024 bytes originais. Em `upload_level()`:

```c
rgba[i] = pal[src[i]] | opaque;
```

`opaque` só é usado como fallback quando nenhuma entrada define alpha. A textura é reexpandida quando a paleta atual muda ou sua versão é incrementada.

Não force toda textura P8 como opaca: o cursor e outros efeitos dependem de alpha zero e de valores intermediários.

## 4. RHW e profundidade

Vértices `D3DFVF_XYZRHW` já estão em coordenadas de tela. O fixed-function:

1. calcula `w = 1 / rhw`;
2. converte X/Y para NDC usando a viewport;
3. limita Z ao intervalo D3D `[0,1]`;
4. depois converte a profundidade D3D para o intervalo GL.

O ponto essencial é:

```glsl
clamp(aPos.z, 0.0, 1.0)
```

antes de `gl_Position.z = gl_Position.z * 2.0 - gl_Position.w`.

## 5. Causa da seta invisível

A seta dos livros/keypad usa um sprite `FVF 0x144` (`XYZRHW|DIFFUSE|TEX1`). A investigação confirmou textura, paleta, alpha, UV, diffuse e posição X/Y corretos. Seus vértices tinham `z=1.000008`; após a conversão, `z>w` e o quad inteiro era clipado.

`GL_DEPTH_TEST` desligado não impede clipping de vértices. O código tentava usar `GL_DEPTH_CLAMP`, mas o Mali-G31 o rejeitava com `GL_INVALID_ENUM` (`0x0500`).

A correção é limitar Z no shader RHW e não chamar `GL_DEPTH_CLAMP`. Não houve alteração em P8, cores, render targets ou apresentação.

## 6. Regra para futuros problemas de profundidade

- não reintroduza `GL_DEPTH_CLAMP` como dependência;
- não desative clipping ou depth globalmente para esconder defeitos;
- registre `x,y,z,rhw`, viewport e os valores convertidos antes de alterar o shader;
- mantenha geometria 3D normal separada do caminho RHW;
- use magenta opaco somente no draw candidato para separar geometria de fragmento.

## 7. Outros pontos de atenção

- `glTexStorage2D` é usado para armazenamento imutável de texturas/render targets;
- erros GL devem ser verificados no draw, não somente no `Present`;
- state blocks não devem ser alterados sem um trace que prove sua participação;
- o fallback diffuse/specular ausente em `ffp_vs()` merece revisão independente: a string atual ignora os argumentos condicionais. Não é a causa do cursor `0x144`, que possui diffuse;
- `v5/v6` usam swizzle por registrador; confirme o tipo declarado antes de generalizar qualquer mudança;
- formatos de 16 bits com `GL_BGRA` e tipos `..._REV` precisam de testes específicos no driver.

## 8. Diagnóstico do cursor

`SH3_CURSOR_DEBUG=1` registra paleta, hashes, alpha, estado, vértices e erros GL do atlas 128×128. `SH3_CURSOR_DUMP=dir` adiciona índices, paleta, RGBA, PPM e PGM. O diretório precisa existir e o modo fica inativo sem essas variáveis.
