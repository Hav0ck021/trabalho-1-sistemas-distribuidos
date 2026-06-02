# Trabalho Prático — Sistemas Distribuídos (trabalho-1)

## Visão geral
- Três exemplos em C para exercícios de Sistemas/Redes:
    - `pipes`: produtor/consumidor usando `pipe()` e `fork()`.
    - `signals`: emissor/receptor que demonstra tratamento de sinais POSIX.
    - `sockets`: aplicação cliente/servidor simples usando TCP sockets.
- O projeto separa interfaces (`include/`) e implementações (`src/`). Há um módulo comum (`src/common`) usado por vários exemplos.


## Estrutura do projeto

```
projects/
    include/
        common/           # headers reutilizáveis (odd, random_generator)
        pipes/
        signals/
        sockets/
    src/
        common/
        pipes/
        signals/
        sockets/
    Makefile            # compila módulos e gera binários em bin/
```

## Requisitos
- Sistema POSIX (Linux)
- Compilador C compatível com C23 (ex.: `gcc`, `clang`)
- `make`

## Compilação
- Compila todos os módulos:

```bash
make -C projects
```

- Compilar apenas um módulo:

```bash
make -C projects sockets
make -C projects pipes
make -C projects signals
```

- Forçar uso do padrão C23 (opcional):

```bash
make -C projects CFLAGS='-std=c23 -Wall -Wextra -O2 -g'
```

- Limpar artefatos:

```bash
make -C projects clean
```


### O que o Makefile faz
- Descobre automaticamente os fontes que contêm `main` e cria os binários correspondentes em `projects/bin/`.
- Compila `src/common/*.c` em `libcommon.a` (`.build/libcommon.a`) e linka nos módulos que usam o código comum.
- Alvos principais: `all` (padrão), `sockets`, `pipes`, `signals`, `clean`.

### Binários gerados (exemplos)
- `projects/bin/pipes/main`
- `projects/bin/signals/receptor`
- `projects/bin/signals/emissor`
- `projects/bin/sockets/consumidor`
- `projects/bin/sockets/produtor`

## Exemplos de execução

### Pipes (produtor/consumidor via fork/pipe)

Executa o par produtor/consumidor localmente:

```bash
# terminal 1
projects/bin/pipes/main 10
```

### Sockets (cliente/servidor)

1. Inicie o consumidor (servidor) em um terminal:

```bash
projects/bin/sockets/consumidor &
```

2. Em outro terminal, rode o produtor:

```bash
projects/bin/sockets/produtor 10
```

Saída esperada: cada número gerado pelo produtor é enviado ao consumidor, que responde se é primo.

### Signals

1. Inicie o receptor em um terminal (modo `busy` ou `block`):

```bash
projects/bin/signals/receptor busy
```

2. Em outro terminal, envie um sinal:

```bash
projects/bin/signals/emissor <PID> <SIGNAL_NUMBER>
```

Exemplo:

```bash
# supondo receptor em execução com PID 12345
projects/bin/signals/emissor 12345 10
```

### Observações importantes
- O código depende de APIs POSIX; execute em Linux.
- Porta padrão usada pelo exemplo de sockets: `5000`. Evite conflitos de porta.
- Para reproduzir estritamente o padrão C23 use `CFLAGS='-std=c23'` ao chamar `make`.
- O `Makefile` gera uma biblioteca comum `libcommon.a` para reduzir duplicação de código (funções como teste de primalidade e gerador aleatório).

## Estrutura e responsabilidades dos módulos
- `include/common/` — headers reutilizáveis (`odd`, `random_generator`).
- `src/common/` — implementações compartilhadas.
- `src/<module>/*` — fontes específicos de cada exemplo.
