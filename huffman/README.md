# Huffman Compressor

Implementação do algoritmo de Huffman em C, com compressor e descompressor de linha de comando.

## Compilação

```bash
gcc main.c encode.c decode.c tree.c heap.c bitio.c -o huffman
```

## Uso

```bash
# Comprimir
./huffman -c arquivo.txt compactado.huff

# Descomprimir
./huffman -d compactado.huff arquivo_restaurado.txt
```

## Estrutura do Projeto

| Arquivo | Responsabilidade |
|---|---|
| `main.c` | CLI, parsing de argumentos |
| `encode.c/h` | Lógica de compressão |
| `decode.c/h` | Lógica de descompressão |
| `tree.c/h` | Construção da árvore de Huffman |
| `heap.c/h` | Min-heap (fila de prioridade) |
| `bitio.c/h` | I/O em nível de bit |

## Formato do Arquivo `.huff`

```
[4 bytes]     Quantidade de símbolos distintos (int32, little-endian)
[count × 9]   Pares: [símbolo (1 byte)] [frequência (int64, little-endian)]
[1 byte]      Bits de padding no último byte do payload (0–7)
[N bytes]     Payload: dados codificados em bits
```

## Resultados de Compressão

| Arquivo | Original | Comprimido | Taxa |
|---|---|---|---|
| `dom_casmurro.txt` (texto ~1MB) | ~1.000.000 bytes | ~565.000 bytes | ~56,5% |
| `test_rep.txt` (alta repetição, 36 B) | 36 bytes | 81 bytes | 225% ⚠️ |
| `test_binary.bin` (executável /bin/ls) | 142.312 bytes | 108.222 bytes | 76,1% |
| `test_all.bin` (todos os 256 bytes × 100) | 25.600 bytes | 27.909 bytes | 109% ⚠️ |

> ⚠️ Arquivos pequenos ou com entropia máxima (todos os bytes equiprováveis) ficam maiores após compressão devido ao overhead do cabeçalho. Esse é o comportamento esperado do algoritmo.

## Observações

- A árvore é reconstruída a partir da tabela de frequências gravada no cabeçalho — nenhuma informação estrutural extra é necessária.
- O campo "bits de lixo" garante que o decodificador não emita bytes extras gerados pelo alinhamento de byte do payload.
- Arquivos binários já comprimidos (`.png`, `.zip`) tendem a ficar ligeiramente maiores após compressão com Huffman, pois sua entropia já é máxima.
