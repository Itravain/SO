# Sistema Operacional em C- para Processador ARM Custom

Este diretorio contem a implementacao de um sistema operacional simples (modo monitor + escalonador) escrito em C-.
O codigo foi projetado para ser compilado pelo compilador C- do projeto e executado no processador ARM custom desenvolvido no laboratorio.

## 1. Visao geral do projeto

O SO implementa:
- interface textual na memoria de video;
- descoberta de programas no HD mapeado em memoria;
- selecao de programas pelo usuario;
- execucao de 1 ou multiplos programas;
- preempcao por timer quando ha multiprogramacao;
- rotinas de interrupcao de clock e termino;
- troca de contexto basica via salvar/restaurar registradores e area de dados.

Arquivo principal:
- `I_OS.c`

Programas de exemplo:
- `Programas_teste/jogo_velha.c`
- `Programas_teste/jogo_memoria.c`

## 2. Arquitetura de execucao

A pilha de software/hardware usada no projeto segue este fluxo:

1. Codigo fonte em C- (`.c` / `.c-`).
2. Compilador C- (`Compiladores/compiler`) gera:
   - AST,
   - tabela de simbolos,
   - TAC,
   - assembly em `outputs/assembly.asm`.
3. Montador Python (`Compiladores/Assembler/assembler.py`) converte assembly em binario (`.bin`).
4. Binarios sao carregados no sistema baseado no processador ARM custom.
5. O SO (este diretorio) gerencia interface, escalonamento e interrupcoes durante a execucao.

## 3. Mapa de memoria usado pelo projeto

No compilador, o gerador de assembly considera as seguintes bases de memoria:

- RAM_BASE = 0
- INSTR_BASE = 2048
- VIDEO_BASE = 6144
- HD_BASE = 11008
- TIMER_BASE = 27392

No SO, as estruturas globais mapeiam os perifericos:
- `VIDEO_MEMORY[4096]`
- `INSTR_MEMORY[4096]`
- `HD_MEMORY[16448]`
- `RAM_MEMORY[2048]`
- `TIMER_CONF[256]`

## 4. Formato dos programas no HD

A funcao `list_prog()` identifica programas lendo `HD_MEMORY` em sequencia.

Formato esperado por programa no HD:
- primeira palavra: tamanho do programa (`curr_size`);
- em seguida: `curr_size` palavras de instrucoes;
- proximo programa inicia em `pos + curr_size + 1`.

A leitura para quando encontra um tamanho `<= 0`.

## 5. Etapas de implementacao do SO

### 5.1 Interface e shell

Funcoes principais:
- `draw_interface()`
- `draw_line()`
- `print_char_at()`
- `print_string_at()`
- `print_int_at()`

O shell:
- lista programas detectados no HD;
- permite mover cursor e marcar programas (`selected[i] = 88`, caractere 'X');
- inicia execucao ao comando de run.

### 5.2 Loader de instrucoes

Funcao:
- `loader(initial_hd_addr, ini_inst_mem_addr, program_size)`

Responsabilidade:
- copiar instrucoes do HD para `INSTR_MEMORY`, normalmente a partir de `so_size` (area apos o SO).

### 5.3 Salvar/restaurar contexto e dados

Funcoes:
- `data_loader()`
- `save_data()`

Mecanismo:
- cada programa selecionado tem uma area de swap no final do HD;
- os 32 primeiros valores guardam registradores temporarios do programa;
- o restante guarda a area de dados do processo (`data_size = swap_size - 32`).

### 5.4 Escalonamento

Funcoes:
- `next_exec_p()`
- `set_prog_swap()`
- `run(prog_id, preemp, initial)`

Politica:
- round-robin simples sobre os programas marcados no menu;
- sem preempcao quando ha apenas 1 programa;
- com preempcao por timer quando ha 2 ou mais programas.

### 5.5 Interrupcoes

Rotinas:
- `ClockInterrupt()`
- `FinishInterrupt()`
- `PrintInterrupt()`

Comportamento:
- `ClockInterrupt()`: salva estado, salva dados em swap, marca programa como ja executado, escolhe proximo e faz branch;
- `FinishInterrupt()`: desliga registradores base/limite, marca programa como finalizado, avanca para proximo se houver;
- `PrintInterrupt()`: emissao simples para debug/sinalizacao.

## 6. Funcao de cada bloco relevante em I_OS.c

- `main()`
  - inicializa parametros de memoria, interface, textos e timer;
  - descobre programas com `list_prog()`;
  - executa loop de shell e despacha programas com `run()`.

- `list_prog()`
  - varre HD e constroi metadados de programas: posicao, tamanho, nome logico.

- `run()`
  - carrega instrucoes do programa;
  - imprime status "Running";
  - salva contexto do SO (na primeira chamada);
  - restaura dados do processo se ele ja rodou antes;
  - habilita timer se necessario;
  - transfere controle com `branch()` / `branch_preemp()`.

- `save_data()` / `data_loader()`
  - implementam a troca de contexto de dados + registradores do processo via HD.

- `draw_interface()`
  - desenha moldura, cursor, lista de programas e selecao.

## 7. Fluxo de funcionamento em tempo de execucao

1. SO inicia e desenha menu.
2. Usuario seleciona 1 ou mais programas.
3. Ao executar:
   - 1 programa: execucao direta sem quantum de timer;
   - multiplos programas: timer habilitado e round-robin.
4. Em interrupcao de clock:
   - estado atual eh salvo;
   - proximo programa selecionado eh restaurado/carregado;
   - controle volta ao processador para continuar execucao.
5. Em interrupcao de termino:
   - programa sai da fila;
   - se ainda ha selecionados, proximo inicia.
6. Quando todos terminam, controle retorna ao shell do SO.

## 8. Como compilar e gerar binarios (toolchain C-)

No diretorio `Compiladores`:

```bash
make
make compile INPUT=../SO/I_OS.c OUTPUT=../SO/I_OS.bin
```

Para programas de teste:

```bash
make compile INPUT=../SO/Programas_teste/jogo_velha.c OUTPUT=bin/jogo_velha.bin
make compile INPUT=../SO/Programas_teste/jogo_memoria.c OUTPUT=bin/jogo_memoria.bin
```

Saidas intermediarias uteis:
- `outputs/arvore.txt`
- `outputs/tabsimb.txt`
- `outputs/codInterm.txt`
- `outputs/assembly.asm`

## 9. Pontos importantes de integracao com o hardware

- O valor de `so_size` define o deslocamento onde os programas de usuario serao carregados em memoria de instrucoes.
- A area de swap no HD depende de `swap_size` e da quantidade de programas selecionados.
- O timer usa `TIMER_CONF` para habilitacao e periodo (`TIMER_CONF[4]`).
- Funcoes especiais como `set_b_l_reg`, `save_reg_mem_so`, `load_reg_mem_so`, `branch` e `branch_preemp` dependem do suporte implementado no compilador/ISA.

## 10. Resumo tecnico

Este SO implementa um microkernel educacional orientado a laboratorio:
- shell em modo texto;
- gerenciamento manual de memoria mapeada;
- escalonamento round-robin;
- troca de contexto com swap em HD;
- integracao direta com um compilador C- e um processador ARM custom.

O resultado eh um ambiente completo de ponta a ponta: da linguagem C- ate a execucao no hardware do projeto.
