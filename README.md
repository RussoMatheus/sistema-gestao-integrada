# Sistema de Gestão Integrada de Operadores e Equipamentos

Sistema em linguagem C, desenvolvido em ambiente acadêmico, para gestão de operadores técnicos, equipamentos e ocorrências dentro de uma operação industrial/técnica.

## Funcionalidades

- **Cadastro de operadores**: nome, ID (4 dígitos), setor, nível operacional (Básico / Intermediário / Supervisor Técnico) e status (Ativo / Inativo / Ocupado / Bloqueado).
- **Cadastro de equipamentos**: ID, tipo, setor associado, estado operacional, nível de prioridade (Baixa / Média / Alta) e operador responsável.
- **Regras de negócio de vínculo**: cada nível de operador só pode responder por uma quantidade limitada de equipamentos, de acordo com a prioridade (ex: equipamentos de prioridade alta exigem Supervisor Técnico).
- **Módulo de atualizações**: alterar status de operador, mudar estado ou setor de um equipamento, registrar ocorrências técnicas (com alerta automático para equipamentos críticos), desativar operadores/equipamentos.
- **Módulo de consultas**: buscar disponibilidade de operador por ID ou nome, consultar estado de um equipamento, listar operadores livres e aptos por setor.
- **Relatórios**: por setor, cruzamento operador × equipamento, recordista de operações por setor, listagem geral de operadores, histórico de ocorrências técnicas.

## Estruturas de dados

O sistema utiliza três `structs` principais (`operador`, `equipamento`, `ocorrencia`) armazenadas em vetores estáticos, com validação de entrada (IDs numéricos, setores no formato `AA00`, nomes só com letras) e tratamento de buffer via `fgets`.

## Como compilar e executar

```bash
gcc -o sistema main.c
./sistema
```

No Windows (usando um terminal com suporte a acentuação, como o Prompt de Comando com `chcp 1252`):

```bash
gcc -o sistema.exe main.c
sistema.exe
```

## Tecnologias

- Linguagem C (padrão C89/C99)
- Manipulação de structs, vetores, strings e ponteiros
- Validação de entrada de dados via `fgets`/`scanf`

## Status

Projeto acadêmico, desenvolvido durante a graduação em Engenharia da Computação (PUC Campinas) para a matéria PROGRAMAÇÃO DE COMPUTADORES (Professora Lucia Filomena de Almeida Guimaraes).
