# Explorando Syscalls do Linux

Este repositório serve como um espaço colaborativo para que cada aluno envie seus próprios scripts que testam e demonstram o funcionamento de diferentes **syscalls** do Linux. Através desses exemplos, espera-se consolidar os conceitos sobre chamadas de sistema, suas funções, parâmetros, valores de retorno e tratamento de erros.

---

## Template para Submissão de Cada Script

Ao submeter um script, inclua no `README` as seguintes informações. Utilize o modelo abaixo:

```markdown
### Nome do Script:
`exemplo_syscall.c`

### Criador:
Seu Nome Completo

### Descrição do que o script faz:
(Descreva em poucas linhas o objetivo do script. Exemplo: "Este script abre um arquivo, lê seu conteúdo e exibe no terminal usando as syscalls open, read e write.")

### Syscalls utilizadas e suas funções no script:
- **`open`** – Abre o arquivo especificado no caminho `"/tmp/teste.txt"` com flags `O_RDONLY`.
- **`read`** – Lê até 1024 bytes do descritor de arquivo retornado por `open` e armazena em um buffer.
- **`write`** – Escreve o conteúdo lido do buffer para a saída padrão (descritor 1 – `STDOUT_FILENO`).
- **`close`** – Fecha o descritor de arquivo após a leitura, liberando os recursos.
```

---
## Lista de Scripts

```markdown
### Nome do Script:
`monitoramento_de_diretorio.c`

### Criador:
Luiz Eduardo Araujo Brayner

### Descrição do que o script faz:
Monitora um diretório usando inotify e exibe eventos de criação, remoção, modificação e movimentação de arquivos em tempo real.

### Syscalls utilizadas e suas funções no script:
- **`inotify_init1`** – Cria uma instância do subsistema inotify e retorna um descritor de arquivo para ser usado nas operações subsequentes de monitoramento.
- **`inotify_add_watch`**  – Adiciona o diretório especificado (ou o atual) à lista de monitoramento do inotify, definindo quais eventos devem ser observados (IN_CREATE, IN_DELETE, IN_MODIFY, IN_MOVE).
- **`read`**  – Lê os eventos ocorridos a partir do descritor retornado por inotify_init1. Cada evento é armazenado em um buffer e posteriormente interpretado para extrair o nome do arquivo e o tipo de operação.
- **`close`**  – Fecha o descritor do inotify quando o programa é encerrado, liberando os recursos alocados pelo kernel.
```

