# Math

Biblioteca matemática em C++17 para operações e estruturas matemáticas voltadas a aplicações gráficas e computação 3D.

## Recursos

- **Vetores:** `Vector2`, `Vector3` e `Vector4`.
- **Matrizes:** `Matrix2`, `Matrix3` e `Matrix4`.
- **Rotações:** `Quaternion`.
- Implementações organizadas em headers (`.hpp`) e arquivos de implementação (`.cpp` / `.tpp`).

## Convenção de nomenclatura

A API distingue operações estáticas e operações de instância pela forma do nome:

| Forma | Significado |
|---|---|
| `__nome(...)` | Método estático que escreve o resultado em um parâmetro de saída (`out`). |
| `_nome(...)` | Método estático que retorna o resultado. |
| `nome(...)` | Método de instância. |

## Requisitos

- Compilador C++ com suporte a C++17 (o Makefile usa `clang++` por padrão).
- GNU Make.
- `ar` para criar a biblioteca estática.

## Compilação

Na raiz do projeto, execute:

```bash
make -j2
```

A biblioteca estática será gerada em:

```text
build/libmath.a
```

Para remover os artefatos de compilação:

```bash
make clean
```

## Estrutura

```text
Math/
├── src/       # Headers e implementações da biblioteca
├── tests/     # Projetos de teste e integração
├── build/     # Objetos e biblioteca compilada (gerados)
├── patches/   # Patches locais (ignorados pelo Git)
└── Makefile
```

## Uso em outro projeto

Inclua o diretório `src/` nos caminhos de include e vincule `build/libmath.a` ao seu executável. Exemplo com `clang++`:

```bash
clang++ -std=c++17 -Isrc main.cpp build/libmath.a -o app
```

Ajuste os caminhos e bibliotecas adicionais conforme as dependências do projeto consumidor.

## Shared library

`make shared` builds `build/std_math.so` as a position-independent shared
library. The public C++ headers remain in `src/`; consumers should include the
needed headers and link with `-L<Math>/build -l:std_math.so`, adding the build
directory to the runtime library search path. `make test-shared` validates the
shared binary with the scalar math, vector, and quaternion APIs.
