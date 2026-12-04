# Vector: dynamic array in C

Study project: a dynamic array (growable vector) implemented from scratch in C,
using `malloc`/`realloc`/`free`.

## What it demonstrates
- Dynamic memory allocation on the heap
- Automatic growth when the array runs out of capacity
- Separation between `size` (elements in use) and `capacity` (space allocated)
- Manual memory management and cleanup with `free`

## How it works
The vector keeps three pieces of information:

- a pointer to the data block
- `size`: how many elements are stored
- `capacity`: how many elements fit before it needs to grow

When `size` reaches `capacity`, the vector allocates a larger block with
`realloc` and keeps the existing elements. <Confirme: dobra a capacidade ou soma um valor fixo?>

## Build and run
```bash
gcc -Wall -Wextra -g -o vector Vector.c
./vector
```

With AddressSanitizer, to catch memory errors:
```bash
gcc -Wall -Wextra -g -fsanitize=address -o vector Vector.c
./vector
```

## Example output
```
<cole aqui a saída real do seu programa>
```

## Known limitations
- <Confirme: guarda só `int`? Não é genérico.>
- <Confirme: checa se `realloc` devolveu NULL antes de sobrescrever o ponteiro?>
- <Confirme: tem função para remover elementos?>

## What I learned
<2 ou 3 frases suas: o que muda entre array fixo e vetor dinâmico, por que
usar uma variável temporária no realloc, por que dobrar a capacidade.>
