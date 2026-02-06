# FotoXop

Editor de imagens desenvolvido em **C** com interface gráfica em **GTK3**, capaz de abrir, editar e salvar imagens no formato **PPM (P3)**, aplicando filtros de processamento de imagem, troca de cores com tolerância e histórico de ações (desfazer) por meio de estruturas de dados clássicas.

> Trabalho prático da disciplina de **Estrutura de Dados I** — Curso de Ciência da Computação, **Universidade Federal do Espírito Santo (UFES / CEUNES)**.

---

## ✨ Funcionalidades

### 🎨 Filtros de Imagem

Todos os filtros estão implementados em [`src/Filtros.c`](src/Filtros.c):

- **Escala de Cinza (`escalaDeCinzaImagem`)**
  Converte uma imagem colorida para tons de cinza utilizando o método de média ponderada nos canais RGB (`0.3 * R + 0.59 * G + 0.11 * B`).
- **Filtro de Sobel (`filtroSobel`)**
  Detecta bordas utilizando duas matrizes de convolução 3×3 (`Gx` e `Gy`) que identificam contornos horizontais e verticais, combinando-os pela magnitude do gradiente ($\sqrt{G_x^2 + G_y^2}$).
- **Filtro de Bordas de Laplace (`deteccaoBordasLaplace`)**
  Detecta bordas aplicando uma matriz de convolução laplaciana 3×3 para realçar contornos verticais e horizontais.
- **Filtro Personalizado — Glitch / TV Antiga (`meuFiltro`)**
  Inspirado em efeitos de *glitch* (com referência a um tutorial do Pixel Buddha no Photoshop) e televisores antigos com interferência. É composto por três etapas aplicadas em sequência:
  1. **`aberracaoCromaticaTv`**: desloca os canais RGB separadamente em direções e intensidades distintas e altera a paleta de cores da imagem, criando bordas avermelhadas, esverdeadas e azuladas.
  2. **`deslocaHorizontal`**: desloca faixas horizontais proporcionais à altura da imagem para a esquerda ou para a direita, reproduzindo o efeito de *glitch* de forma adaptável a diferentes resoluções.
  3. **`listasTv`**: percorre a imagem a cada 5 pixels de altura adicionando linhas horizontais sutis, simulando o ruído característico de televisores antigos.

### 🔄 Troca de Cores

Permite substituir uma cor específica da imagem por uma nova cor desejada, com ajuste de **tolerância** para capturar variações próximas à cor original — útil para corrigir tons em fotografias, alterar cores de logotipos ou modificar a paleta de uma imagem.

### ↩️ Desfazer (Undo)

Permite reverter as alterações realizadas na imagem na ordem inversa em que foram aplicadas.

---

## 🖼️ Exemplos e Resultados

As imagens originais no formato `.ppm` utilizadas nos testes estão disponíveis em [`Exemplos/Originais/`](Exemplos/Originais/). Abaixo estão os resultados dos filtros e da troca de cores documentados no relatório.

### Imagens Originais de Referência

| Astronauta (`astronaut.ppm`) | Tóquio (`Tokyo.ppm`) |
| :---: | :---: |
| <img src="Exemplos/Resultados/astronaut_original.png" alt="Astronauta original" height="260"> | <img src="Exemplos/Resultados/tokyo_original.png" alt="Tóquio original" height="260"> |

### Escala de Cinza

| Astronauta — Escala de Cinza | Tóquio — Escala de Cinza |
| :---: | :---: |
| <img src="Exemplos/Resultados/astronaut_cinza.png" alt="Astronauta com filtro de escala de cinza" height="260"> | <img src="Exemplos/Resultados/tokyo_cinza.png" alt="Tóquio com filtro de escala de cinza" height="260"> |

### Filtro de Sobel

| Astronauta — Sobel | Tóquio — Sobel |
| :---: | :---: |
| <img src="Exemplos/Resultados/astronaut_sobel.png" alt="Astronauta com filtro de Sobel" height="260"> | <img src="Exemplos/Resultados/tokyo_sobel.png" alt="Tóquio com filtro de Sobel" height="260"> |

### Filtro de Bordas de Laplace

| Astronauta — Laplace | Tóquio — Laplace |
| :---: | :---: |
| <img src="Exemplos/Resultados/astronaut_laplace.png" alt="Astronauta com filtro de Laplace" height="260"> | <img src="Exemplos/Resultados/tokyo_laplace.png" alt="Tóquio com filtro de Laplace" height="260"> |

### Filtro Personalizado (`meuFiltro` — Glitch / TV Antiga)

| Astronauta — Filtro Personalizado | Tóquio — Filtro Personalizado |
| :---: | :---: |
| <img src="Exemplos/Resultados/astronaut_glitch.png" alt="Astronauta com filtro personalizado" height="260"> | <img src="Exemplos/Resultados/tokyo_glitch.png" alt="Tóquio com filtro personalizado" height="260"> |

### Troca de Cores

- **Tolerância `0` (cor exata):** substituição de `[255, 0, 0]` por `[0, 0, 0]` em `RGB.ppm`:

| Original (`RGB.ppm`) | Após Troca de Cores (`tol = 0`) |
| :---: | :---: |
| <img src="Exemplos/Resultados/rgb_original.png" alt="RGB original" width="360"> | <img src="Exemplos/Resultados/rgb_troca_cor.png" alt="RGB com troca de cores" width="360"> |

- **Tolerância `> 0` (faixa de cores):** substituição de `[36, 95, 213]` por `[200, 70, 70]` com tolerância `110` em `Tokyo.ppm`:

| Original (`Tokyo.ppm`) | Após Troca de Cores (`tol = 110`) |
| :---: | :---: |
| <img src="Exemplos/Resultados/tokyo_original.png" alt="Tóquio original" height="300"> | <img src="Exemplos/Resultados/tokyo_troca_cor.png" alt="Tóquio com troca de cores" height="300"> |

---

## 🧱 Estruturas de Dados Utilizadas

- **Pilha ([`src/Pilha.c`](src/Pilha.c) / [`src/Pilha.h`](src/Pilha.h))**
  Utilizada para implementar a funcionalidade de **desfazer (undo)** seguindo o princípio **LIFO** (*Last In, First Out*). Antes de cada modificação, uma cópia da imagem atual é empilhada (`push`); ao acionar *desfazer*, o estado anterior é desempilhado (`pop`), passa a ser a imagem atual e a versão descartada é liberada da memória.
- **Árvore AVL ([`src/AVL.c`](src/AVL.c) / [`src/AVL.h`](src/AVL.h))**
  Utilizada para **indexação de cores**, mantendo o balanceamento automático para reduzir a complexidade de busca em conjuntos com grande variedade de cores distintas. Tem papel central na eficiência da funcionalidade de **troca de cores**.
- **Lista Encadeada ([`src/Lista.c`](src/Lista.c) / [`src/Lista.h`](src/Lista.h))**
  Armazena as posições (`linha`, `coluna`) dos pixels correspondentes a cada cor indexada na Árvore AVL e acumula os pixels encontrados durante as buscas com tolerância.

---

## 📁 Estrutura do Projeto

```text
.
├── README.md                     # Documentação principal do projeto
├── GTK_Linux.md                  # Guia de instalação do GTK3 no Linux
├── Relatorio.pdf                 # Relatório completo do desenvolvimento
├── src/                          # Código-fonte, interface e build
│   ├── main.c                    # Ponto de entrada e seleção da etapa de execução/testes
│   ├── UI.c / UI.h               # Interface gráfica em GTK3
│   ├── estilo.css                # Estilização da interface GTK
│   ├── Imagem.c / Imagem.h       # Alocação, cópia, leitura e gravação de imagens PPM (P3)
│   ├── Cor.c / Cor.h             # Representação RGB, comparação e distância entre cores
│   ├── Filtros.c / Filtros.h     # Escala de cinza, Sobel, Laplace e filtro personalizado (meuFiltro)
│   ├── AVL.c / AVL.h             # Árvore AVL para indexação e busca de cores
│   ├── Pilha.c / Pilha.h         # Pilha LIFO para o histórico de desfazer (undo)
│   ├── Lista.c / Lista.h         # Lista encadeada de posições de pixels
│   ├── Testes.c / Testes.h       # Suíte de testes automatizados das etapas
│   ├── Util.c / Util.h           # Utilitários, tipos auxiliares e definição da ETAPA
│   ├── gtk.supp                  # Supressões do LeakSanitizer para GTK3
│   └── Makefile                  # Regras de compilação, execução e sanitizers
└── Exemplos/
    ├── Originais/                # Imagens originais em PPM (P3) para abrir no programa
    │   ├── astronaut.ppm
    │   ├── boy.ppm
    │   ├── Breaking_Bad.ppm
    │   ├── RGB.ppm
    │   └── Tokyo.ppm
    └── Resultados/               # Imagens PNG de exemplo exibidas neste README
```

---

## 🛠️ Pré-requisitos

Para compilar e executar o projeto no Linux, instale o compilador C (`gcc`), `make`, `pkg-config` e a biblioteca de desenvolvimento do **GTK3** (veja mais detalhes em [`GTK_Linux.md`](GTK_Linux.md)):

- **Ubuntu / Debian / Linux Mint:**
  ```bash
  sudo apt update
  sudo apt install build-essential pkg-config libgtk-3-dev
  ```
- **Fedora:**
  ```bash
  sudo dnf install gcc make pkg-config gtk3-devel
  ```
- **Arch Linux / Manjaro:**
  ```bash
  sudo pacman -S base-devel pkgconf gtk3
  ```

Verifique se o GTK3 foi reconhecido corretamente:
```bash
pkg-config --modversion gtk+-3.0
```

---

## 🚀 Como Compilar e Executar

Entre na pasta `src/` para compilar e executar o programa (mantendo o diretório de trabalho em `src/` para carregar corretamente o `estilo.css` e o `gtk.supp`):

1. **Acessar a pasta de código-fonte e compilar:**
   ```bash
   cd src
   make
   ```
2. **Executar o programa:**
   ```bash
   make run
   ```
   Ou diretamente pelo executável gerado:
   ```bash
   ./FotoXop.exe
   ```
3. **Compilar e executar com AddressSanitizer / LeakSanitizer (opcional):**
   ```bash
   make clean && make ASAN=1 run
   ```
4. **Limpar arquivos compilados:**
   ```bash
   make clean
   ```

> **Dica:** A etapa de execução (interface gráfica e/ou bateria de testes unitários) é controlada pela constante `ETAPA` em [`src/Util.h`](src/Util.h).

---

## 📚 Aprendizados

Conforme descrito na conclusão do relatório, o desenvolvimento do **FotoXop** consolidou na prática:
- Aplicação real de **Pilha**, **Lista Encadeada** e **Árvore AVL** em um sistema interativo;
- Manipulação de imagens digitais no formato **PPM (P3)**;
- Implementação de algoritmos de processamento de imagens (convolução, detecção de bordas e efeitos visuais);
- Otimização de buscas e gerenciamento manual de memória em linguagem C.
