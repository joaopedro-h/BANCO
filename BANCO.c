#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>
void salvarDados();

struct Conta
{
    int numeroConta;
    char nome[100];
    float saldo;
};

typedef struct Conta Conta; 

Conta cadastros[1000]; /*Foi definido aqui que só é possível criar 1000 structs "Conta", ou seja 1000 cadastros*/
int total = 0;

void criarConta(){

    if (total >= 1000)  /*If colocado para controlar o limite de cadastros possíveis, sendo o total máximo 1000.*/
    {
        printf("Limite atingido!\n\n"); 
        return;
    }
        
    printf("Insira o número da conta: ");
    scanf("%d", &cadastros[total].numeroConta);
    getchar();

    printf("Insira o nome do titular da conta: ");
    fgets(cadastros[total].nome, 100, stdin);
    cadastros[total].nome[strcspn(cadastros[total].nome, "\n")] = '\0';

    printf("Insira o saldo da conta: ");
    scanf("%f", &cadastros[total].saldo);
    getchar();

    total++; /*total++ adicionado para contabilizar o cadastro criado.*/

    system("cls");
    salvarDados();
}

void depositar(){

    float valorDeposito;
    int numeroBusca;

    printf("Insira o número da conta: ");
    scanf("%d", &numeroBusca);
    getchar();

    for (int i = 0; i < total; i++) /*Usado o i para navegar entre os arrays, pois está declarado com valor 0, assim buscando a informações guardada no índice 0 do vetor.*/
    {
        if (numeroBusca == cadastros[i].numeroConta)
        {
            printf("Conta encontrada!\n\n");
            printf("< Detalhes da conta >\n");
            printf("Número da conta: %d\n", cadastros[i].numeroConta);
            printf("Nome do titular: %s\n", cadastros[i].nome);
            printf("Saldo atual: R$%.0f\n\n", cadastros[i].saldo);
            printf("Insira o valor do depósito: ");
            scanf("%f", &valorDeposito);

            if (valorDeposito < 0)
            {
                printf("Insira um valor válido para depósito!\n\n");
                return;
            }
            
            cadastros[i].saldo = cadastros[i].saldo + valorDeposito;

            printf("Depósito feito com sucesso!\nSaldo total: R$%.0f\n\n", cadastros[i].saldo);
            salvarDados();
            return;
        } 
    }
            printf("Conta não encontrada!\n\n");
            return;
}

void sacar(){

    float valorSaque;
    int numeroBusca;

    printf("Insira o número da conta: ");
    scanf("%d", &numeroBusca);
    getchar();

    for (int i = 0; i < total; i++)  /*Usado o i para navegar entre os arrays, pois está declarado com valor 0, assim buscando a informações guardada no índice 0 do vetor.*/
    {
        if (numeroBusca == cadastros[i].numeroConta)
        {
            printf("Conta encontrada!\n\n");
            printf("< Detalhes da conta >\n");
            printf("Número da conta: %d\n", cadastros[i].numeroConta);
            printf("Nome do titular: %s\n", cadastros[i].nome);
            printf("Saldo atual: R$%.0f\n\n", cadastros[i].saldo);
            printf("Insira o valor do saque: ");
            scanf("%f", &valorSaque);

            if (valorSaque > cadastros[i].saldo)
            {
                printf("Saldo para saque insuficiente!\n\n");
                return;
            }

            cadastros[i].saldo = cadastros[i].saldo - valorSaque;

            printf("Saque feito com sucesso!\nSaldo total: R$%.0f\n\n", cadastros[i].saldo);
            salvarDados();
            return;
        }
    }       
            printf("Conta não encontrada!\n\n");
            return;
}

void transferir(){

    int contaSaque, contaDeposito;
    float valorSaque;

    int encontrouDeposito = 0; /*Utilizado para validar se foi encontrado a conta*/
    int encontrouSaque = 0;    /*Utilizado para validar se foi encontrado a conta*/
    int indiceSaque = -1; /*Significa : ainda não encontrei a conta.*/

        printf("Insira o número da conta para saque: ");
        scanf("%d", &contaSaque);
        getchar();
               
        printf("Insira o número da conta para depósito: ");
        scanf("%d", &contaDeposito);
        getchar();

        for (int i = 0; i < total; i++)
        {
            if (contaSaque == cadastros[i].numeroConta)
            {
                encontrouSaque = 1; /*Foi definido como valor 1 caso a conta fosse encontrada.*/

                indiceSaque = i; /*Dentro do for foi declarado que indiceSaque terá o valor de i.*/  
                /*Ou seja, se encontrou na posição 0 é indiceSaque = 0, se encontrou na posição 2 é indiceSaque = 2 e etc.. (Se não encontrou o indiceSaque continua -1)*/

                printf("Conta remetente encontrada!\n\n");
                printf("< Detalhes da conta >\n");
                printf("Número da conta: %d\n", cadastros[i].numeroConta);
                printf("Nome do titular: %s\n", cadastros[i].nome);
                printf("Saldo atual: R$%.0f\n", cadastros[i].saldo);
                printf("Insira o valor do saque: ");        
                scanf("%f", &valorSaque);

                if (valorSaque > cadastros[i].saldo)
                {
                    printf("Saldo para saque insuficiente!\n\n");
                    return;
                }

                cadastros[i].saldo -= valorSaque;
                break;  /*break utilizado para encerrar o saque.*/  /*Não foi utilizado return; pois iria encerrar toda a função.*/
            }         
        }

            if (!encontrouSaque)   /* ! inverte o valor, ele transforma (1 em 0) e (0 em 1), assim fazendo o encontrouSaque passar de 1 para 0.*/  /* Seria a mesma coisa que if (encontrouSaque == 0)*/
            {
                printf("Conta remetente não encontrada!\n\n");  /*Validação se a conta de saque realmente existe*/
                return;
            }
            
                
        for (int i = 0; i < total; i++)
        {
            if (contaDeposito == cadastros[i].numeroConta)
            {   
                encontrouDeposito = 1; /*Foi definido como valor 1 caso a conta fosse encontrada.*/

                printf("\nConta recebedora encontrada!\n\n");
                printf("< Detalhes da conta >\n");
                printf("Número da conta: %d\n", cadastros[i].numeroConta);
                printf("Nome do titular: %s\n", cadastros[i].nome);
                printf("Saldo atual: R$%.0f\n", cadastros[i].saldo);

                cadastros[i].saldo += valorSaque;
                printf("Saldo após depósito: R$%.0f\n\n", cadastros[i].saldo);
                salvarDados();
                break;  /*break utilizado para encerrar o saque.*/  /*Não foi utilizado return; pois iria encerrar toda a função.*/
            }
        }

            if (!encontrouDeposito)  /* ! inverte o valor, ele transforma (1 em 0) e (0 em 1), assim fazendo o encontrouSaque passar de 1 para 0.*/  /* Seria a mesma coisa que if (encontrouSaque == 0)*/
            {
                printf("\nConta recebedora não encontrada!\n");
                printf("Valor será devolvido à conta de origem.\n\n");

                cadastros[indiceSaque].saldo += valorSaque;
                printf("Saldo reembolsado: R$%.0f\n\n", cadastros[indiceSaque].saldo);
                salvarDados();
                return;
            }
}

void consultar(){

    int numeroConsulta;

    printf("Insira o número da conta que deseja consultar: ");
    scanf("%d", &numeroConsulta);
    getchar();

    for (int i = 0; i < total; i++)  /*Usado o i para navegar entre os arrays, pois está declarado com valor 0, assim buscando a informações guardada no índice 0 do vetor.*/
    {
       if (numeroConsulta == cadastros[i].numeroConta)
       {
            printf("Conta encontrada!\n\n");
            printf("< Detalhes da conta >\n");
            printf("Número da conta: %d\n", cadastros[i].numeroConta);
            printf("Nome do titular: %s\n", cadastros[i].nome);
            printf("Saldo atual: R$%.0f\n\n", cadastros[i].saldo);
            return;
       }
    }
            printf("Conta não encontrada!\n\n");
            return;
}

void listarContas(){

    printf("< Segue as contas cadastradas >\n\n");

    for (int i = 0; i < total; i++)  /*Usado o i para navegar entre os arrays, pois está declarado com valor 0, assim buscando a informações guardada no índice 0 do vetor.*/
    {
            printf("Número da conta: %d\n", cadastros[i].numeroConta);
            printf("Nome do titular: %s\n", cadastros[i].nome);
            printf("Saldo atual: R$%.0f\n\n", cadastros[i].saldo);  
    }
            return;
}

void remover(){

    int codigoRemover;
    
    printf("Insira o número da conta que deseja fechar: ");
    scanf("%d", &codigoRemover);
    getchar();

    for (int i = 0; i < total; i++)
    {
        if (codigoRemover == cadastros[i].numeroConta)
        {
            printf("Conta removida com sucesso!\n\n");

            for (int j = i; j < total - 1; j++){  /*for adicionado para fazer a realocaçação do array, assim deletando o cadastro corretamente*/
            cadastros[j] = cadastros[j + 1];
            }

            total--;
            salvarDados();
            return;
        }
    }
            printf("Conta não encontrada!\n\n");
            return;
}

void salvarDados(){   /*Função criada para gerar um arquivo de texto para armazenar as informações, funcionando como uma especíe de banco de dados.*/

    FILE *point_cadastros;

    point_cadastros = fopen("cadastrosbanco.txt", "w");

        if (point_cadastros == NULL)
        {
            printf("Arquivo não encontrado!\n");
            return;
        }
    
    for (int i = 0; i < total; i++)
    {
        fprintf(point_cadastros, "%d;%s;%f\n",
            cadastros[i].numeroConta,
            cadastros[i].nome,
            cadastros[i].saldo);
    }
            fclose(point_cadastros);
}

void carregarDados(){   /*Função criada para carregar os dados salvos pelo o usuário.*/

    FILE *point_cadastros;

    point_cadastros = fopen("cadastrosbanco.txt", "r");

        if (point_cadastros == NULL)
        {
            printf("Arquivo não encontrado!\n");
            total = 0;
            return;
        }
        
    while (fscanf(point_cadastros, "%d;%99[^;];%f\n",
                
            &cadastros[total].numeroConta,
            cadastros[total].nome,
            &cadastros[total].saldo) == 3 ){
        
            total ++;
    }
            fclose(point_cadastros);
}

int main(){
setlocale(LC_ALL, "Portuguese");

carregarDados(); /*Função chamada no ínicio para carregar os dados salvos.*/
int opcao;

    do
    {   
        printf("=====================\n");
        printf("1 - Criar conta.\n");
        printf("2 - Depositar.\n");
        printf("3 - Sacar.\n");
        printf("4 - Transferir.\n");
        printf("5 - Consultar saldo.\n");
        printf("6 - Listar contas.\n");
        printf("7 - Fechar conta.\n");
        printf("0 - Sair.\n");
        printf("=====================\n");
        scanf("%d", &opcao);
        getchar();
    
        switch (opcao)
        {
        case 1:
            criarConta();
            break;
        
        case 2:
            depositar();
            break;
    
        case 3:
            sacar();
            break;
    
        case 4:
            transferir();
            break;
    
        case 5:
            consultar();
            break;
        case 6:
            listarContas();
            break;

        case 7:
            remover();
            break;
    
        case 0:
            printf("Desconectando..");
            break;

        default:
            printf("Opção inválida!\n\n");
            break;
        }
        
    } while (opcao != 0);
}