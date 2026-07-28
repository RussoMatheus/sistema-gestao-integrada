#include <stdio.h>
#include <string.h>
#include <locale.h>
#include <ctype.h>

#define MAX_OPERADORES   50
#define MAX_EQUIPAMENTOS 150
#define MAX_OCORRENCIAS  200


typedef struct
{
    char nome[71];
    int  id_operador;
    char setor[5];
    int  nivel_operacional;
    int  status;
    int  qtd_operacoes;
    int  ativo;
} operador;

typedef struct
{
    char id[4];
    char tipo[30];
    char setor_associado[5];
    int  estado_operacional;
    int  nivel_prioridade;
    int  id_operador_responsavel;
    int  ativo;
} equipamento;

typedef struct
{
    int  id_ocorrencia;
    char id_equipamento[4];
    int  id_operador_relator;
    char descricao[101];
    int  gravidade;
} ocorrencia;

void limpa()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int ler_inteiro()
{
    int valor;
    while(scanf("%d", &valor) != 1)
    {
        printf("[ERRO] <DIGITE APENAS NUMEROS>\n");
        limpa();
        printf("<?>: ");
    }
    limpa();
    return valor;
}

void maiusculo(char texto[])
{
    int i;
    for(i = 0; texto[i] != '\0'; i++)
    {
        texto[i] = toupper(texto[i]);
    }
}


void perg_nome_op(char nome_destino[], int tamanho)
{
    int i;
    int valido = 0;
    int tamanho_real;
    int letras_invalidas;

    do {
        letras_invalidas = 0;
        printf("<Digite o nome do operador>: ");
        fgets(nome_destino, tamanho, stdin);

        if (strchr(nome_destino, '\n') == NULL)
        {
            printf("[ERRO] <NOME MUITO COMPRIDO>\n");
            limpa();
            continue;
        }

        nome_destino[strcspn(nome_destino, "\n")] = '\0';
        tamanho_real = strlen(nome_destino);

        if(tamanho_real == 0)
        {
            letras_invalidas++;
        }

        for(i = 0; i < tamanho_real; i++)
        {
            if(!isalpha(nome_destino[i]) && nome_destino[i] != ' ')
            {
                letras_invalidas++;
            }
        }

        if(letras_invalidas == 0)
        {
            valido = 1;
            printf("<NOME SALVO>\n");
        }
        else
        {
            printf("[ERRO] <USE APENAS LETRAS E ESPACOS>\n");
        }
    } while(!valido);
}

int perg_id_op(int *id_destino)
{
    char buffer[7];
    int i;
    int valor_calculado = 0;

    printf("<Digite o ID do operador (exatamente 4 numeros)>: ");
    fgets(buffer, sizeof(buffer), stdin);

    if (strchr(buffer, '\n') == NULL)
    {
        printf("[ERRO] <O ID EXCEDEU O LIMITE DE 4 NUMEROS>\n");
        limpa();
        return 0;
    }

    buffer[strcspn(buffer, "\n")] = '\0';

    if (strlen(buffer) != 4 || !isdigit(buffer[0]) || !isdigit(buffer[1]) || !isdigit(buffer[2]) || !isdigit(buffer[3]))
    {
        printf("[ERRO] <O ID DEVE CONTER EXATAMENTE 4 NUMEROS>\n");
        return 0;
    }

    for (i = 0; i < 4; i++)
    {
        valor_calculado = (valor_calculado * 10) + (buffer[i] - '0');
    }

    *id_destino = valor_calculado;
    printf("<ID SALVO>\n");
    return 1;
}


int perg_setor(char setor_destino[], int tamanho)
{
    char buffer[6];

    printf("<Digite o setor (EX: AA00 - exatamente 2 letras e 2 numeros)>: ");
    fgets(buffer, sizeof(buffer), stdin);

    if (strchr(buffer, '\n') == NULL)
    {
        printf("[ERRO] <O SETOR EXCEDEU O LIMITE DE CARACTERES MÁXIMO>\n");
        limpa();
        return 0;
    }

    buffer[strcspn(buffer, "\n")] = '\0';
    maiusculo(buffer);

    if (strlen(buffer) == 4 && isalpha(buffer[0]) && isalpha(buffer[1]) && isdigit(buffer[2]) && isdigit(buffer[3]))
    {
        strcpy(setor_destino, buffer);
        printf("<SETOR SALVO>\n");
        return 1;
    }
    else
    {
        printf("[ERRO] <O SETOR DEVE TER EXATAMENTE 2 LETRAS SEGUIDAS DE 2 NUMEROS>\n");
        return 0;
    }
}

int niv_op()
{
    int niv_op_digitado;

    do {
        printf("<Qual o nivel operacional do profissional?>\n");
        printf("[1]-Basico\n[2]-Intermediario\n[3]-Supervisor Tecnico\n");
        printf("<?>: ");
        niv_op_digitado = ler_inteiro();

        if(niv_op_digitado < 1 || niv_op_digitado > 3)
        {
            printf("[ERRO] <OPCAO INVALIDA>\n");
        }
        else
        {
            printf("<NIVEL OPERACIONAL SELECIONADO>\n");
        }

    } while(niv_op_digitado < 1 || niv_op_digitado > 3);

    return niv_op_digitado;
}

int status_op()
{
    int status_op_digitado;

    do {
        printf("<Qual a disponibilidade do operador?>\n");
        printf("[1]-Ativo\n[2]-Inativo\n[3]-Ocupado\n[4]-Bloqueado\n");
        printf("<?>: ");
        status_op_digitado = ler_inteiro();

        if(status_op_digitado < 1 || status_op_digitado > 4)
        {
            printf("[ERRO] <OPCAO INVALIDA>\n");
        }
        else
        {
            printf("<STATUS OPERACIONAL SELECIONADO>\n");
        }

    } while(status_op_digitado < 1 || status_op_digitado > 4);

    return status_op_digitado;
}

int perg_id_eq(char id_destino[], int tamanho)
{
    char buffer[5];

    printf("<Digite o ID do equipamento (EX: A01 - exatamente 1 letra e 2 numeros)>: ");
    fgets(buffer, sizeof(buffer), stdin);

    if (strchr(buffer, '\n') == NULL)
    {
        printf("[ERRO] <O ID EXCEDEU O LIMITE DE CARACTERES MÁXIMO>\n");
        limpa();
        return 0;
    }

    buffer[strcspn(buffer, "\n")] = '\0';
    maiusculo(buffer);

    if (strlen(buffer) == 3 && isalpha(buffer[0]) && isdigit(buffer[1]) && isdigit(buffer[2]))
    {
        strcpy(id_destino, buffer);
        printf("<ID SALVO>\n");
        return 1;
    }
    else
    {
        printf("[ERRO] <O ID DO EQUIPAMENTO DEVE TER EXATAMENTE 1 LETRA SEGUIDA DE 2 NUMEROS>\n");
        return 0;
    }
}

void perg_tipo_eq(char tipo_destino[], int tamanho)
{
    int valido = 0;
    int tamanho_real;

    do {
        printf("<Digite o TIPO do equipamento>: ");
        fgets(tipo_destino, tamanho, stdin);

        if (strchr(tipo_destino, '\n') == NULL)
        {
            printf("[ERRO] <TIPO MUITO COMPRIDO>\n");
            limpa();
            continue;
        }

        tipo_destino[strcspn(tipo_destino, "\n")] = '\0';
        tamanho_real = strlen(tipo_destino);

        if (tamanho_real == 0)
        {
            printf("[ERRO] <O TIPO NAO PODE SER VAZIO>\n");
        }
        else
        {
            valido = 1;
            printf("<TIPO SALVO>\n");
        }
    } while (!valido);
}

int estado_eq()
{
    int estado_digitado;

    do {
        printf("Qual o estado operacional do equipamento?\n");
        printf("[1]-Ativo\n[2]-Inativo\n[3]-Em manutencao\n");
        printf("<?>: ");
        estado_digitado = ler_inteiro();

        if(estado_digitado < 1 || estado_digitado > 3)
        {
            printf("[ERRO] <OPCAO INVALIDA>\n");
        }
        else
        {
            printf("<ESTADO OPERACIONAL SELECIONADO>\n");
        }

    } while(estado_digitado < 1 || estado_digitado > 3);

    return estado_digitado;
}

int prioridade_eq()
{
    int prioridade_digitada;

    do {
        printf("Qual o nivel de prioridade deste equipamento?\n");
        printf("[1]-Baixa\n[2]-Media\n[3]-Alta\n");
        printf("<?>: ");
        prioridade_digitada = ler_inteiro();

        if(prioridade_digitada < 1 || prioridade_digitada > 3)
        {
            printf("[ERRO] <OPCAO INVALIDA>\n");
        }
        else
        {
            printf("<PRIORIDADE SELECIONADA>\n");
        }

    } while(prioridade_digitada < 1 || prioridade_digitada > 3);

    return prioridade_digitada;
}

int validar_vinculo(operador lista_ops[], int total_ops, equipamento lista_eqs[], int total_eqs, int id_op_procurado, int prioridade_novo_eq)
{
    int i;
    int idx_op    = -1;
    int qtd_baixa = 0;
    int qtd_media = 0;
    int qtd_alta  = 0;

    for(i = 0; i < total_ops; i++)
    {
        if(lista_ops[i].id_operador == id_op_procurado && lista_ops[i].ativo)
        {
            idx_op = i;
            break;
        }
    }

    if(idx_op == -1)
    {
        printf("[ERRO] <OPERADOR RESPONSAVEL NAO ENCONTRADO OU INATIVO>\n");
        return 0;
    }

    for(i = 0; i < total_eqs; i++)
    {
        if(lista_eqs[i].ativo && lista_eqs[i].id_operador_responsavel == id_op_procurado)
        {
            if(lista_eqs[i].nivel_prioridade == 1)
            {
                qtd_baixa++;
            }
            else if(lista_eqs[i].nivel_prioridade == 2)
            {
                qtd_media++;
            }
            else if(lista_eqs[i].nivel_prioridade == 3)
            {
                qtd_alta++;
            }
        }
    }

    if(prioridade_novo_eq == 1)
    {
        if(lista_ops[idx_op].nivel_operacional == 1 && qtd_baixa >= 1)
        {
            printf("[ERRO] <OPERADOR BASICO JA POSSUI O LIMITE DE 1 EQUIPAMENTO DE PRIORIDADE BAIXA>\n");
            return 0;
        }
        if(lista_ops[idx_op].nivel_operacional == 2 && qtd_baixa >= 2)
        {
            printf("[ERRO] <OPERADOR INTERMEDIARIO JA POSSUI O LIMITE DE 2 EQUIPAMENTOS DE PRIORIDADE BAIXA>\n");
            return 0;
        }
        if(lista_ops[idx_op].nivel_operacional == 3 && qtd_baixa >= 3)
        {
            printf("[ERRO] <SUPERVISOR JA POSSUI O LIMITE DE 3 EQUIPAMENTOS DE PRIORIDADE BAIXA>\n");
            return 0;
        }
    }
    else if(prioridade_novo_eq == 2)
    {
        if(lista_ops[idx_op].nivel_operacional == 1)
        {
            printf("[ERRO] <EQUIPAMENTO DE PRIORIDADE MEDIA NAO PODE SER OPERADO POR NIVEL BASICO>\n");
            return 0;
        }
        if(lista_ops[idx_op].nivel_operacional == 2 && qtd_media >= 1)
        {
            printf("[ERRO] <OPERADOR INTERMEDIARIO JA POSSUI O LIMITE DE 1 EQUIPAMENTO DE PRIORIDADE MEDIA>\n");
            return 0;
        }
        if(lista_ops[idx_op].nivel_operacional == 3 && qtd_media >= 2)
        {
            printf("[ERRO] <SUPERVISOR JA POSSUI O LIMITE DE 2 EQUIPAMENTOS DE PRIORIDADE MEDIA>\n");
            return 0;
        }
    }
    else if(prioridade_novo_eq == 3)
    {
        if(lista_ops[idx_op].nivel_operacional == 1 || lista_ops[idx_op].nivel_operacional == 2)
        {
            printf("[ERRO] <EQUIPAMENTO DE PRIORIDADE ALTA CRITICA EXIGE NIVEL DE SUPERVISOR TECNICO>\n");
            return 0;
        }
        if(lista_ops[idx_op].nivel_operacional == 3 && qtd_alta >= 1)
        {
            printf("[ERRO] <SUPERVISOR JA POSSUI O LIMITE DE 1 EQUIPAMENTO DE PRIORIDADE ALTA SIMULTANEO>\n");
            return 0;
        }
    }

    return 1;
}

void listar_todos_operadores(operador lista_operadores[], int total_operadores)
{
    int i;
    int encontrou = 0;

    for(i = 0; i < total_operadores; i++)
    {
        if(lista_operadores[i].ativo)
        {
            encontrou = 1;
            printf("\nID: %04d | Nome: %s | Setor: %s ", lista_operadores[i].id_operador, lista_operadores[i].nome, lista_operadores[i].setor);

            switch(lista_operadores[i].nivel_operacional)
            {
                case 1: printf("| Nivel: Basico "); break;
                case 2: printf("| Nivel: Intermediario "); break;
                case 3: printf("| Nivel: Supervisor Tecnico "); break;
            }
            switch(lista_operadores[i].status)
            {
                case 1: printf("| Status: Ativo\n"); break;
                case 2: printf("| Status: Inativo\n"); break;
                case 3: printf("| Status: Ocupado\n"); break;
                case 4: printf("| Status: Bloqueado\n"); break;
            }
            printf("| Operacoes Realizadas: %d\n", lista_operadores[i].qtd_operacoes);
        }
    }

    if(!encontrou)
    {
        printf("<NENHUM OPERADOR ATIVO CADASTRADO>\n");
    }
}

int main()
{
    operador    lista_operadores[MAX_OPERADORES];
    equipamento lista_equipamentos[MAX_EQUIPAMENTOS];
    ocorrencia  lista_ocorrencias[MAX_OCORRENCIAS];

    int total_operadores   = 0;
    int total_equipamentos = 0;
    int total_ocorrencias  = 0;
    int opcao_menu;
    int i;
    int j;
    int id_provisorio;
    int duplicado;
    int id_resp_provisorio;
    int prioridade_provisoria;
    int eq_duplicado;
    int sub_opcao;
    int sub_consulta;
    int sub_relatorio;
    int id_procurado;
    int achou;
    int tipo_busca;
    int idx_eq;
    int idx_op;
    int cont_op;
    int cont_eq;
    int cont_livres;
    int encontrou_vinculo;
    int max_operacoes;
    int idx_recordista;
    int apto;
    int id_busca;
    int prioridade_alvo;
    int id_responsavel;
    int id_op_provisorio;
    int total_setores_vistos;
    int setor_ja_visto;
    int k;
    char id_eq_provisorio[4];
    char setores_vistos[MAX_OPERADORES][5];
    char id_eq_procurado[4];
    char setor_busca[5];
    char nome_procurado[71];
    char nome_operador_atrelado[71];
    char nome_op[71];
    char setor_alvo[5];
    char nome_busca_upper[71];
    char nome_op_upper[71];

    setlocale(LC_ALL, "Portuguese");

    do {
        printf("\n==========================================");
        printf("\n------<SISTEMA DE GESTAO INTEGRADA>------\n");
        printf("[1]-Cadastrar operador\n[2]-Cadastrar equipamento\n[3]-Listar operadores\n[4]-Listar equipamentos\n[5]-Modulo de atualizacoes\n[6]-Modulo de consultas\n[7]-Relatorios\n[0]-Sair do sistema\n");
        printf("==========================================\n");
        printf("<?>: ");
        opcao_menu = ler_inteiro();

        switch(opcao_menu)
        {


        case 1:
            printf("\n---<CADASTRO DE OPERADOR>---\n");
            if(total_operadores >= MAX_OPERADORES)
            {
                printf("[ERRO] <LIMITE TOTAL DE OPERADORES ATINGIDO>\n");
            }
            else
            {
                if(!perg_id_op(&id_provisorio))
                {
                    printf("<CADASTRO CANCELADO. VOLTANDO AO MENU>\n");
                    break;
                }

                duplicado = 0;
                for(i = 0; i < total_operadores; i++)
                {
                    if(lista_operadores[i].id_operador == id_provisorio && lista_operadores[i].ativo)
                    {
                        duplicado = 1;
                        break;
                    }
                }

                if(duplicado)
                {
                    printf("[ERRO] <ID DUPLICADO. VOLTANDO AO MENU>\n");
                }
                else
                {
                    lista_operadores[total_operadores].id_operador = id_provisorio;
                    perg_nome_op(lista_operadores[total_operadores].nome, sizeof(lista_operadores[total_operadores].nome));

                    if(!perg_setor(lista_operadores[total_operadores].setor, sizeof(lista_operadores[total_operadores].setor)))
                    {
                        printf("<CADASTRO CANCELADO. VOLTANDO AO MENU>\n");
                        break;
                    }

                    lista_operadores[total_operadores].nivel_operacional = niv_op();
                    lista_operadores[total_operadores].status             = status_op();
                    lista_operadores[total_operadores].qtd_operacoes      = 0;
                    lista_operadores[total_operadores].ativo               = 1;
                    total_operadores++;
                    printf("\n<OPERADOR CADASTRADO COM SUCESSO>\n");
                }
            }
            break;

        case 2:
            printf("\n---<CADASTRO DE EQUIPAMENTO>---\n");
            if(total_equipamentos >= MAX_EQUIPAMENTOS)
            {
                printf("[ERRO] <LIMITE TOTAL DE EQUIPAMENTOS ATINGIDO>\n");
            }
            else
            {
                if(!perg_id_eq(id_eq_provisorio, sizeof(id_eq_provisorio)))
                {
                    printf("<CADASTRO CANCELADO. VOLTANDO AO MENU>\n");
                    break;
                }

                eq_duplicado = 0;
                for(i = 0; i < total_equipamentos; i++)
                {
                    if(strcmp(lista_equipamentos[i].id, id_eq_provisorio) == 0 && lista_equipamentos[i].ativo)
                    {
                        eq_duplicado = 1;
                        break;
                    }
                }

                if(eq_duplicado)
                {
                    printf("[ERRO] <ID DE EQUIPAMENTO DUPLICADO. VOLTANDO AO MENU>\n");
                }
                else
                {
                    prioridade_provisoria = prioridade_eq();

                    if(!perg_id_op(&id_resp_provisorio))
                    {
                        printf("[ERRO] <CADASTRO DE EQUIPAMENTO CANCELADO. VOLTANDO AO MENU>\n");
                        break;
                    }

                    if(!validar_vinculo(lista_operadores, total_operadores, lista_equipamentos, total_equipamentos, id_resp_provisorio, prioridade_provisoria))
                    {
                        printf("[ERRO] <CADASTRO DE EQUIPAMENTO CANCELADO. VOLTANDO AO MENU>\n");
                    }
                    else
                    {
                        strcpy(lista_equipamentos[total_equipamentos].id, id_eq_provisorio);
                        perg_tipo_eq(lista_equipamentos[total_equipamentos].tipo, sizeof(lista_equipamentos[total_equipamentos].tipo));

                        if(!perg_setor(lista_equipamentos[total_equipamentos].setor_associado, sizeof(lista_equipamentos[total_equipamentos].setor_associado)))
                        {
                            printf("<CADASTRO CANCELADO. VOLTANDO AO MENU>\n");
                            break;
                        }

                        lista_equipamentos[total_equipamentos].estado_operacional     = estado_eq();
                        lista_equipamentos[total_equipamentos].nivel_prioridade       = prioridade_provisoria;
                        lista_equipamentos[total_equipamentos].id_operador_responsavel = id_resp_provisorio;
                        lista_equipamentos[total_equipamentos].ativo                   = 1;

                        for(i = 0; i < total_operadores; i++)
                        {
                            if(lista_operadores[i].id_operador == id_resp_provisorio)
                            {
                                lista_operadores[i].qtd_operacoes++;
                                break;
                            }
                        }

                        total_equipamentos++;
                        printf("\n<EQUIPAMENTO CADASTRADO E VINCULADO COM SUCESSO>\n");
                    }
                }
            }
            break;

        case 3:
            printf("\n---<OPERADORES CADASTRADOS>---\n");
            listar_todos_operadores(lista_operadores, total_operadores);
            break;

        case 4:
            printf("\n---<EQUIPAMENTOS CADASTRADOS>---\n");
            if(total_equipamentos == 0)
            {
                printf("<NENHUM EQUIPAMENTO CADASTRADO AINDA>\n");
            }
            else
            {
                for(i = 0; i < total_equipamentos; i++)
                {
                    if(lista_equipamentos[i].ativo)
                    {
                        if(lista_equipamentos[i].nivel_prioridade == 3)
                        {
                            printf("[CRITICO] ");
                        }
                        else
                        {
                            printf("[NORMAL]  ");
                        }

                        printf("ID: %s | Tipo: %s | Setor: %s ", lista_equipamentos[i].id, lista_equipamentos[i].tipo, lista_equipamentos[i].setor_associado);

                        switch(lista_equipamentos[i].nivel_prioridade)
                        {
                            case 1: printf("| Prioridade: Baixa "); break;
                            case 2: printf("| Prioridade: Media "); break;
                            case 3: printf("| Prioridade: ALTA  "); break;
                        }

                        switch(lista_equipamentos[i].estado_operacional)
                        {
                            case 1: printf("| Estado: Ativo "); break;
                            case 2: printf("| Estado: Inativo "); break;
                            case 3: printf("| Estado: Em Manutencao "); break;
                        }

                        id_busca = lista_equipamentos[i].id_operador_responsavel;
                        strcpy(nome_operador_atrelado, "<NAO ENCONTRADO>");

                        for(j = 0; j < total_operadores; j++)
                        {
                            if(lista_operadores[j].id_operador == id_busca && lista_operadores[j].ativo)
                            {
                                strcpy(nome_operador_atrelado, lista_operadores[j].nome);
                                break;
                            }
                        }
                        printf("| Resp: ID %04d (%s)\n", id_busca, nome_operador_atrelado);
                    }
                }
            }
            break;

        case 5:
            printf("\n---<MODULO DE ATUALIZACOES>---\n");
            printf("[1]-Atualizar status de um operador\n[2]-Alterar estado de um equipamento\n[3]-Mover equipamento de setor\n[4]-Registrar ocorrencia tecnica\n[5]-Desativar operador\n[6]-Desativar equipamento\n[0]-Voltar ao menu\n");
            printf("<?>: ");
            sub_opcao = ler_inteiro();

            switch(sub_opcao)
            {
            case 1:
                achou = 0;
                printf("<Digite o ID do operador que deseja modificar>: ");
                id_procurado = ler_inteiro();

                for(i = 0; i < total_operadores; i++)
                {
                    if(lista_operadores[i].id_operador == id_procurado && lista_operadores[i].ativo)
                    {
                        lista_operadores[i].status = status_op();
                        printf("<STATUS ATUALIZADO COM SUCESSO>\n");
                        achou = 1;
                        break;
                    }
                }
                if(!achou)
                {
                    printf("[ERRO] <OPERADOR NAO ENCONTRADO>\n");
                }
                break;

            case 2:
                achou = 0;

                if(!perg_id_eq(id_eq_procurado, sizeof(id_eq_procurado)))
                {
                    printf("<OPERACAO CANCELADA. VOLTANDO AO MENU>\n");
                    break;
                }

                for(i = 0; i < total_equipamentos; i++)
                {
                    if(strcmp(lista_equipamentos[i].id, id_eq_procurado) == 0 && lista_equipamentos[i].ativo)
                    {
                        lista_equipamentos[i].estado_operacional = estado_eq();
                        printf("<EQUIPAMENTO ATUALIZADO COM SUCESSO>\n");

                        if(lista_equipamentos[i].nivel_prioridade == 3 && lista_equipamentos[i].estado_operacional == 3)
                        {
                            printf("\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
                            printf("[ALERTA AUTOMATICO - SETOR %s]\n", lista_equipamentos[i].setor_associado);
                            printf("ATT: O EQUIPAMENTO CRITICO '%s' (%s) ENTROU EM MANUTENCAO!\n", lista_equipamentos[i].id, lista_equipamentos[i].tipo);
                            printf("RISCO DE INCONSISTENCIA OPERACIONAL. NOTIFICAR SUPERVISAO.\n");
                            printf("!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
                        }
                        achou = 1;
                        break;
                    }
                }
                if(!achou)
                {
                    printf("[ERRO] <EQUIPAMENTO NAO ENCONTRADO>\n");
                }
                break;

            case 3:
                achou = 0;

                if(!perg_id_eq(id_eq_procurado, sizeof(id_eq_procurado)))
                {
                    printf("<OPERACAO CANCELADA. VOLTANDO AO MENU>\n");
                    break;
                }

                for(i = 0; i < total_equipamentos; i++)
                {
                    if(strcmp(lista_equipamentos[i].id, id_eq_procurado) == 0 && lista_equipamentos[i].ativo)
                    {
                        printf("<Defina o novo setor para o equipamento>\n");

                        if(!perg_setor(lista_equipamentos[i].setor_associado, sizeof(lista_equipamentos[i].setor_associado)))
                        {
                            printf("<OPERACAO CANCELADA. VOLTANDO AO MENU>\n");
                            break;
                        }

                        printf("<EQUIPAMENTO MOVIDO COM SUCESSO>\n");
                        achou = 1;
                        break;
                    }
                }
                if(!achou)
                {
                    printf("[ERRO] <EQUIPAMENTO NAO ENCONTRADO>\n");
                }
                break;

            case 4:
                printf("\n---<REGISTRAR OCORRENCIA TECNICA>---\n");
                if(total_ocorrencias >= MAX_OCORRENCIAS)
                {
                    printf("[ERRO] <LIMITE DE REGISTRO DE OCORRENCIAS ATINGIDO>\n");
                }
                else
                {
                    idx_eq = -1;

                    if(!perg_id_eq(id_eq_procurado, sizeof(id_eq_procurado)))
                    {
                        printf("<OPERACAO CANCELADA. VOLTANDO AO MENU>\n");
                        break;
                    }

                    for(i = 0; i < total_equipamentos; i++)
                    {
                        if(strcmp(lista_equipamentos[i].id, id_eq_procurado) == 0 && lista_equipamentos[i].ativo)
                        {
                            idx_eq = i;
                            break;
                        }
                    }

                    if(idx_eq == -1)
                    {
                        printf("[ERRO] <EQUIPAMENTO NAO ENCONTRADO>\n");
                    }
                    else
                    {
                        idx_op = -1;
                        printf("<Digite o ID do operador que identificou o problema>: ");
                        id_op_provisorio = ler_inteiro();

                        for(i = 0; i < total_operadores; i++)
                        {
                            if(lista_operadores[i].id_operador == id_op_provisorio && lista_operadores[i].ativo)
                            {
                                idx_op = i;
                                break;
                            }
                        }

                        if(idx_op == -1)
                        {
                            printf("[ERRO] <OPERADOR RESPONSAVEL NAO CADASTRADO>\n");
                        }
                        else
                        {
                            lista_ocorrencias[total_ocorrencias].id_ocorrencia       = total_ocorrencias + 1;
                            lista_ocorrencias[total_ocorrencias].id_operador_relator  = id_op_provisorio;
                            strcpy(lista_ocorrencias[total_ocorrencias].id_equipamento, id_eq_procurado);

                            printf("<Descreva brevemente a falha (max 100 caracteres)>: ");
                            if(fgets(lista_ocorrencias[total_ocorrencias].descricao, sizeof(lista_ocorrencias[total_ocorrencias].descricao), stdin) == NULL)
                            {
                                lista_ocorrencias[total_ocorrencias].descricao[0] = '\0';
                            }
                            lista_ocorrencias[total_ocorrencias].descricao[strcspn(lista_ocorrencias[total_ocorrencias].descricao, "\n")] = '\0';

                            do {
                                printf("<Nivel de gravidade> [1]-Leve | [2]-Moderada | [3]-Gravissima: ");
                                lista_ocorrencias[total_ocorrencias].gravidade = ler_inteiro();

                                if(lista_ocorrencias[total_ocorrencias].gravidade < 1 || lista_ocorrencias[total_ocorrencias].gravidade > 3)
                                {
                                    printf("[ERRO] <OPCAO INVALIDA>\n");
                                }

                            } while(lista_ocorrencias[total_ocorrencias].gravidade < 1 || lista_ocorrencias[total_ocorrencias].gravidade > 3);

                            lista_equipamentos[idx_eq].estado_operacional = 3;
                            lista_operadores[idx_op].qtd_operacoes++;

                            printf("\n<OCORRENCIA Nro %d REGISTRADA COM SUCESSO>\n", lista_ocorrencias[total_ocorrencias].id_ocorrencia);
                            printf("<O EQUIPAMENTO '%s' FOI ALTERADO AUTOMATICAMENTE PARA EM MANUTENCAO>\n", id_eq_procurado);

                            if(lista_equipamentos[idx_eq].nivel_prioridade == 3)
                            {
                                printf("\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
                                printf("[ALERTA AUTOMATICO - CRITICO - SETOR %s]\n", lista_equipamentos[idx_eq].setor_associado);
                                printf("ATT: FALHA GRAVE DETECTADA NO MODULO CRITICO '%s'!\n", lista_equipamentos[idx_eq].id);
                                printf("!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n");
                            }

                            total_ocorrencias++;
                        }
                    }
                }
                break;

            case 5:
                achou = 0;
                printf("<ID do operador para desativar>: ");
                id_procurado = ler_inteiro();

                for(i = 0; i < total_operadores; i++)
                {
                    if(lista_operadores[i].id_operador == id_procurado && lista_operadores[i].ativo)
                    {
                        lista_operadores[i].ativo = 0;

                        for(j = 0; j < total_equipamentos; j++)
                        {
                            if(lista_equipamentos[j].ativo && lista_equipamentos[j].id_operador_responsavel == id_procurado)
                            {
                                lista_operadores[i].qtd_operacoes--;
                            }
                        }

                        printf("<OPERADOR DESATIVADO COM SUCESSO>\n");
                        achou = 1;
                        break;
                    }
                }
                if(!achou)
                {
                    printf("[ERRO] <OPERADOR NAO ENCONTRADO OU JA INATIVO>\n");
                }
                break;

            case 6:
                achou = 0;

                if(!perg_id_eq(id_eq_procurado, sizeof(id_eq_procurado)))
                {
                    printf("<OPERACAO CANCELADA. VOLTANDO AO MENU>\n");
                    break;
                }

                for(i = 0; i < total_equipamentos; i++)
                {
                    if(strcmp(lista_equipamentos[i].id, id_eq_procurado) == 0 && lista_equipamentos[i].ativo)
                    {
                        lista_equipamentos[i].ativo = 0;

                        for(j = 0; j < total_operadores; j++)
                        {
                            if(lista_operadores[j].id_operador == lista_equipamentos[i].id_operador_responsavel && lista_operadores[j].ativo)
                            {
                                lista_operadores[j].qtd_operacoes--;
                                break;
                            }
                        }

                        printf("<EQUIPAMENTO DESATIVADO COM SUCESSO>\n");
                        achou = 1;
                        break;
                    }
                }
                if(!achou)
                {
                    printf("[ERRO] <EQUIPAMENTO NAO ENCONTRADO OU JA INATIVO>\n");
                }
                break;

            case 0:
                break;

            default:
                printf("[ERRO] <OPCAO INVALIDA NO MENU DE ATUALIZACOES>\n");
                break;
            }
            break;


        case 6:
            printf("\n---<MODULO DE CONSULTAS>---\n");
            printf("[1]-Pesquisar disponibilidade de operador (por ID ou Nome)\n[2]-Consultar estado de um equipamento\n[3]-Buscar operadores livres por setor e equipamento\n[0]-Voltar ao menu inicial\n");
            printf("<?>: ");
            sub_consulta = ler_inteiro();

            switch(sub_consulta)
            {
            case 1:
                printf("\n---<PESQUISAR DISPONIBILIDADE DE OPERADOR>---\n");
                printf("[1]-Pesquisar por ID\n[2]-Pesquisar por NOME\n");
                printf("<?>: ");
                tipo_busca = ler_inteiro();
                achou      = 0;

                if(tipo_busca == 1)
                {
                    printf("<Digite o ID do operador>: ");
                    id_procurado = ler_inteiro();

                    for(i = 0; i < total_operadores; i++)
                    {
                        if(lista_operadores[i].id_operador == id_procurado && lista_operadores[i].ativo)
                        {
                            achou = 1;
                            printf("\n[Encontrado] Operador: %s | Status: ", lista_operadores[i].nome);
                            if(lista_operadores[i].status == 1)
                            {
                                printf("<ATIVO> (LIVRE)\n");
                            }
                            else
                            {
                                printf("<INDISPONIVEL> (OCUPADO/INATIVO/BLOQUEADO)\n");
                            }
                            break;
                        }
                    }
                }
                else
                {
                    if(tipo_busca == 2)
                    {
                        int valido_busca = 0;
                        do {
                            printf("<Digite o nome do operador>: ");
                            fgets(nome_procurado, sizeof(nome_procurado), stdin);

                            if(strchr(nome_procurado, '\n') == NULL)
                            {
                                printf("[ERRO] <NOME MUITO COMPRIDO>\n");
                                limpa();
                                continue;
                            }

                            nome_procurado[strcspn(nome_procurado, "\n")] = '\0';

                            if(strlen(nome_procurado) == 0)
                            {
                                printf("[ERRO] <O NOME NAO PODE SER VAZIO>\n");
                            }
                            else
                            {
                                valido_busca = 1;
                            }
                        } while(!valido_busca);

                        strcpy(nome_busca_upper, nome_procurado);
                        maiusculo(nome_busca_upper);

                        for(i = 0; i < total_operadores; i++)
                        {
                            if(lista_operadores[i].ativo)
                            {
                                strcpy(nome_op_upper, lista_operadores[i].nome);
                                maiusculo(nome_op_upper);

                                if(strstr(nome_op_upper, nome_busca_upper) != NULL)
                                {
                                    achou = 1;
                                    printf("\n[Encontrado] ID: %04d | Operador: %s | Status: ", lista_operadores[i].id_operador, lista_operadores[i].nome);
                                    if(lista_operadores[i].status == 1)
                                    {
                                        printf("ATIVO (LIVRE)\n");
                                    }
                                    else
                                    {
                                        printf("INDISPONIVEL\n");
                                    }
                                }
                            }
                        }
                    }
                    else
                    {
                        printf("[ERRO] <OPCAO DE BUSCA INVALIDA>\n");
                    }
                }

                if(!achou && (tipo_busca == 1 || tipo_busca == 2))
                {
                    printf("[ERRO] <NENHUM OPERADOR ENCONTRADO COM ESSE TERMO>\n");
                }
                break;

            case 2:
                achou = 0;

                if(!perg_id_eq(id_eq_procurado, sizeof(id_eq_procurado)))
                {
                    printf("<OPERACAO CANCELADA. VOLTANDO AO MENU>\n");
                    break;
                }

                for(i = 0; i < total_equipamentos; i++)
                {
                    if(strcmp(lista_equipamentos[i].id, id_eq_procurado) == 0 && lista_equipamentos[i].ativo)
                    {
                        printf("Equipamento: %s | Tipo: %s | Estado: ", lista_equipamentos[i].id, lista_equipamentos[i].tipo);
                        switch(lista_equipamentos[i].estado_operacional)
                        {
                            case 1: printf("Ativo\n");         break;
                            case 2: printf("Inativo\n");       break;
                            case 3: printf("Em Manutencao\n"); break;
                        }
                        achou = 1;
                        break;
                    }
                }
                if(!achou)
                {
                    printf("[ERRO] <EQUIPAMENTO NAO ENCONTRADO>\n");
                }
                break;

            case 3:
                printf("\n---<BUSCA DE OPERADORES APTOS E LIVRES>---\n");
                idx_eq = -1;

                if(!perg_id_eq(id_eq_procurado, sizeof(id_eq_procurado)))
                {
                    printf("<OPERACAO CANCELADA. VOLTANDO AO MENU>\n");
                    break;
                }

                for(i = 0; i < total_equipamentos; i++)
                {
                    if(strcmp(lista_equipamentos[i].id, id_eq_procurado) == 0 && lista_equipamentos[i].ativo)
                    {
                        idx_eq = i;
                        break;
                    }
                }

                if(idx_eq == -1)
                {
                    printf("[ERRO] <EQUIPAMENTO NAO ENCONTRADO>\n");
                }
                else
                {
                    cont_livres     = 0;
                    prioridade_alvo = lista_equipamentos[idx_eq].nivel_prioridade;
                    strcpy(setor_alvo, lista_equipamentos[idx_eq].setor_associado);

                    printf("Requisitos para o equipamento %s [Setor: %s | Prioridade: %d]\n", id_eq_procurado, setor_alvo, prioridade_alvo);
                    printf(">> OPERADORES DISPONIVEIS E APTOS:\n");

                    for(i = 0; i < total_operadores; i++)
                    {
                        if(strcmp(lista_operadores[i].setor, setor_alvo) == 0 && lista_operadores[i].status == 1 && lista_operadores[i].ativo)
                        {
                            apto = 0;
                            if(prioridade_alvo == 1)
                            {
                                apto = 1;
                            }
                            else
                            {
                                if(prioridade_alvo == 2 && (lista_operadores[i].nivel_operacional == 2 || lista_operadores[i].nivel_operacional == 3))
                                {
                                    apto = 1;
                                }
                                else
                                {
                                    if(prioridade_alvo == 3 && lista_operadores[i].nivel_operacional == 3)
                                    {
                                        apto = 1;
                                    }
                                }
                            }

                            if(apto)
                            {
                                printf("- ID: %04d | Nome: %s | Nivel: %d\n", lista_operadores[i].id_operador, lista_operadores[i].nome, lista_operadores[i].nivel_operacional);
                                cont_livres++;
                            }
                        }
                    }
                    if(cont_livres == 0)
                    {
                        printf("<NENHUM OPERADOR LIVRE COMPATIVEL NESTE SETOR NO MOMENTO>\n");
                    }
                }
                break;

            case 0:
                break;

            default:
                printf("[ERRO] <OPCAO INVALIDA NO MENU DE CONSULTAS>\n");
                break;
            }
            break;


        case 7:
            printf("\n---<MODULO DE RELATORIOS>---\n");
            printf("[1]-Relatorio filtrado por setor\n[2]-Relatorio cruzado (Operador x Equipamento) por setor\n[3]-Recordista de operacoes por setor\n[4]-Listar todos os operadores\n[5]-Historico de ocorrencias tecnicas\n[0]-Voltar ao menu inicial\n");
            printf("<?>: ");
            sub_relatorio = ler_inteiro();

            switch(sub_relatorio)
            {
            case 1:
                cont_op = 0;
                cont_eq = 0;
                printf("\n---<RELATORIO FILTRADO POR SETOR>---\n");

                if(!perg_setor(setor_busca, sizeof(setor_busca)))
                {
                    printf("<OPERACAO CANCELADA. VOLTANDO AO MENU>\n");
                    break;
                }

                printf("\n>>> OPERADORES DO SETOR %s:\n", setor_busca);
                for(i = 0; i < total_operadores; i++)
                {
                    if(strcmp(lista_operadores[i].setor, setor_busca) == 0 && lista_operadores[i].ativo)
                    {
                        printf("- ID: %04d | Nome: %s | Status: ", lista_operadores[i].id_operador, lista_operadores[i].nome);
                        switch(lista_operadores[i].status)
                        {
                            case 1: printf("Ativo\n");     break;
                            case 2: printf("Inativo\n");   break;
                            case 3: printf("Ocupado\n");   break;
                            case 4: printf("Bloqueado\n"); break;
                        }
                        cont_op++;
                    }
                }
                if(cont_op == 0)
                {
                    printf("<NENHUM OPERADOR ALOCADO NESSE SETOR>\n");
                }

                printf("\n>>> EQUIPAMENTOS DO SETOR %s:\n", setor_busca);
                for(i = 0; i < total_equipamentos; i++)
                {
                    if(strcmp(lista_equipamentos[i].setor_associado, setor_busca) == 0 && lista_equipamentos[i].ativo)
                    {
                        printf("- ID: %s | Tipo: %s | Estado: ", lista_equipamentos[i].id, lista_equipamentos[i].tipo);
                        switch(lista_equipamentos[i].estado_operacional)
                        {
                            case 1: printf("Ativo\n");         break;
                            case 2: printf("Inativo\n");       break;
                            case 3: printf("Em Manutencao\n"); break;
                        }
                        cont_eq++;
                    }
                }
                if(cont_eq == 0)
                {
                    printf("<NENHUM EQUIPAMENTO ALOCADO NESSE SETOR>\n");
                }
                break;

            case 2:
                encontrou_vinculo = 0;
                printf("\n---<RELATORIO DE VINCULOS OPERACIONAIS>---\n");

                if(!perg_setor(setor_busca, sizeof(setor_busca)))
                {
                    printf("<OPERACAO CANCELADA. VOLTANDO AO MENU>\n");
                    break;
                }

                printf("\nCruzamento - Setor: %s\n", setor_busca);
                printf("--------------------------------------------------\n");

                for(i = 0; i < total_equipamentos; i++)
                {
                    if(strcmp(lista_equipamentos[i].setor_associado, setor_busca) == 0 && lista_equipamentos[i].ativo)
                    {
                        id_responsavel = lista_equipamentos[i].id_operador_responsavel;
                        strcpy(nome_op, "Nao Vinculado");

                        for(j = 0; j < total_operadores; j++)
                        {
                            if(lista_operadores[j].id_operador == id_responsavel && lista_operadores[j].ativo)
                            {
                                strcpy(nome_op, lista_operadores[j].nome);
                                break;
                            }
                        }

                        printf("Equipamento: %s (%s) --> Responsavel: ID %04d [%s]\n", lista_equipamentos[i].id, lista_equipamentos[i].tipo, id_responsavel, nome_op);
                        encontrou_vinculo = 1;
                    }
                }
                if(!encontrou_vinculo)
                {
                    printf("<NENHUM VINCULO ATIVO ENCONTRADO PARA O SETOR %s>\n", setor_busca);
                }
                break;

            case 3:
                printf("\n---<RECORDISTAS DE OPERACOES POR SETOR>---\n");

                total_setores_vistos = 0;

                for(i = 0; i < total_operadores; i++)
                {
                    if(!lista_operadores[i].ativo)
                    {
                        continue;
                    }

                    setor_ja_visto = 0;

                    for(k = 0; k < total_setores_vistos; k++)
                    {
                        if(strcmp(setores_vistos[k], lista_operadores[i].setor) == 0)
                        {
                            setor_ja_visto = 1;
                            break;
                        }
                    }

                    if(!setor_ja_visto)
                    {
                        strcpy(setores_vistos[total_setores_vistos], lista_operadores[i].setor);
                        total_setores_vistos++;
                    }
                }

                if(total_setores_vistos == 0)
                {
                    printf("<NENHUM OPERADOR ATIVO CADASTRADO>\n");
                }
                else
                {
                    for(k = 0; k < total_setores_vistos; k++)
                    {
                        max_operacoes  = -1;
                        idx_recordista = -1;

                        for(i = 0; i < total_operadores; i++)
                        {
                            if(strcmp(lista_operadores[i].setor, setores_vistos[k]) == 0 && lista_operadores[i].ativo)
                            {
                                if(lista_operadores[i].qtd_operacoes > max_operacoes)
                                {
                                    max_operacoes  = lista_operadores[i].qtd_operacoes;
                                    idx_recordista = i;
                                }
                            }
                        }

                        if(idx_recordista != -1)
                        {
                            printf("\nSetor %s -> Recordista: %s (ID: %04d) | Operacoes: %d\n",
                                   setores_vistos[k],
                                   lista_operadores[idx_recordista].nome,
                                   lista_operadores[idx_recordista].id_operador,
                                   lista_operadores[idx_recordista].qtd_operacoes);
                        }
                    }
                }
                break;

            case 4:
                printf("\n---<LISTAGEM GERAL DE OPERADORES>---\n");
                listar_todos_operadores(lista_operadores, total_operadores);
                break;

            case 5:
                printf("\n---<HISTORICO DE OCORRENCIAS TECNICAS>---\n");
                if(total_ocorrencias == 0)
                {
                    printf("<NENHUMA OCORRENCIA REGISTRADA NO SISTEMA>\n");
                }
                else
                {
                    for(i = 0; i < total_ocorrencias; i++)
                    {
                        printf("\nOcorrencia Nro: %d | Equipamento: %s | Op. Relator: ID %04d\n", lista_ocorrencias[i].id_ocorrencia, lista_ocorrencias[i].id_equipamento, lista_ocorrencias[i].id_operador_relator);
                        printf("Descricao: %s\n", lista_ocorrencias[i].descricao);
                        printf("Gravidade: ");
                        switch(lista_ocorrencias[i].gravidade)
                        {
                            case 1: printf("Leve\n");       break;
                            case 2: printf("Moderada\n");   break;
                            case 3: printf("Gravissima\n"); break;
                        }
                        printf("-----------------------------------------\n");
                    }
                }
                break;

            case 0:
                break;

            default:
                printf("[ERRO] <OPCAO DE RELATORIO INVALIDA>\n");
                break;
            }
            break;

        case 0:
            printf("\n============<SISTEMA ENCERRADO>============\n");
            break;

        default:
            printf("[ERRO] <OPCAO INVALIDA>\n");
            break;
        }

    } while(opcao_menu != 0);

    return 0;
}
