#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

/*Variáveis*/
int n_agencia = 0;
int n_conta = 0;
bool autenticacao = false;
bool sair_sessao = false;
bool sair_servico = false;
int servico = 0;
float deposito = 0;
float saldo = 0;
char mensagem[20];
int n_transacoes;
float extrato[5] = {0, 0, 0, 0, 0}; 

void limpaBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int telaInicio(){
    /* Exibe tela para o usuári decidir de entra em sua conta ou se encerra a aplicação */
    n_transacoes = 0;
    int entrar = 0;
    system("clear");
    printf("------ ------------------------------\n");
    printf("        SISTEMA BANCÁRIO\n");
    printf("------------------------------------\n\n");
    printf("Digite 1 (um) para acessar sua conta bancária ou digite 2 (dois) para encerrar o aplicativo.\n\nOpção: ");
    scanf("%d", &entrar);
    limpaBuffer();

    return entrar;
}

void telaAutenticacao(){
    bool sairTela = false;
    while (!sairTela)
    {
        /* Exibe tela para o usuário entrar em sua conta bancária */
        system("clear");
        printf("------------------------------------\n");
        printf("           AUTENTICAÇÃO\n");
        printf("------------------------------------\n\n");

        printf("Agência: 123 | Conta: 5678\n\nAtenção!! Os números de agência e conta estão visíveis apenas para fins de teste.\n\n");                
        
        printf("Insira o número da agência: ");
        scanf("%d", &n_agencia);                
        printf("Insira o número da conta: ");
        scanf("%d", &n_conta);
        limpaBuffer();

        if (n_agencia == 123 && n_conta == 5678){
            autenticacao = true;
            sairTela = true;
        } else {
            int resp;
            printf("\n\nDados incorretos! Deseja tentar novamente?\n\n");
            printf("1 - SIM\n2 - NÃO\n\nResposta: ");
            scanf("%d", &resp);

            if (resp == 1){
                system("clear");
            } else if (resp == 2){
                sairTela = true;
            }           
        }
    }
}

int telaMenuPrincipal(){
    int tr_disponiveis = 5 - n_transacoes;
    /* Exibe tela do menu principal da conta bancária */
    system("clear");
    printf("------------------------------------\n");
    printf("          TELA INICIAL\n");
    printf("------------------------------------\n");
    printf("Transações disponíveis: %d     ", tr_disponiveis);
    printf("%s", mensagem);
    printf("\n\n1 - DEPÓSITO\n");
    printf("2 - SAQUE\n");
    printf("3 - SALDO\n");
    printf("4 - EXTRATO\n");
    printf("5 - SAIR DA SESSÃO\n\n");
    printf("Escolha: ");

    return scanf("%d", &servico);
}

void telaDeposito(){
    sair_servico = false;
    while (!sair_servico)
    {
        int opcao = 0;

        if (n_transacoes >= 5){ /* Verifica se o usuário ultrapassou o limite de 10 transações*/
            printf("\n\nVocê excedeu o número de transações por sessão. Pressione ENTER para continuar e reinicie a sua sessão.");
            sair_servico = true;
            getchar();
        } else {
            /*Exibe o menu da tela DEPÓSITO*/
            system("clear");
            printf("------------------------------------\n");
            printf("        TELA DE DEPÓSITO\n");
            printf("------------------------------------\n");
            printf("Digite o valor que deseja depositar ou digite 0 (zero) para sair\n\n");
            printf("Valor: ");
            
            
            /*Verifica se a entrada é uma letra ou caractere especial ao invés de um número*/
            if (scanf("%f", &deposito) != 1){
                limpaBuffer();
                printf("\n\nLetras e caracteres especiais não são entradas válidas! Pressione ENTER para continuar e insira uma opção válida..");
                getchar();
            } else {       
                limpaBuffer();
                
                if (deposito == 0){ /*Volta para o menu inicial caso o usuário digite 0*/
                    sair_servico = true;

                } else{ /*Realiza a transação de depósito*/
                    saldo = saldo + deposito;
                    n_transacoes++;

                    extrato[n_transacoes - 1] = deposito; /*insere o valor no vetor que armazena as transações*/

                    printf("\nTransação realizada com sucesso!\n");

                    printf("\n1 - Realizar outro depósito");
                    printf("\n2 - Voltar ao menu inicial\n\n");
                    printf("Escolha: ");
                    scanf("%d", &opcao);
                    limpaBuffer();

                    switch (opcao)
                    {
                        case 1:/* Volta para a tela depósito*/                        
                            break;

                        case 2:/*Informa ao menu inicial*/
                            sair_servico = true;
                            break;

                        default:/*Informa que o usuário escolheu uma opção inválida*/
                            printf("\nVocê escolheu uma opção inválida! Pressione ENTER e escolha novamente.");
                            getchar();
                    }
                } 
            }
        }

                     
    }
}

void telaSaque(){
    sair_servico = false;
    while (!sair_servico)
    {
        system("clear");
        float valor_saque = 0;
        int opcao = 0;

        if (n_transacoes >= 5){ /* Verifica se o usuário ultrapassou o limite de 10 transações*/
            printf("\n\nVocê excedeu o número de transações por sessão. Pressione ENTER para continuar e reinicie a sua sessão.");
            sair_servico = true;
            getchar();
        } else {
            /*Exibe o menu da tela SAQUE */
            printf("------------------------------------\n");
            printf("        TELA DE SAQUE\n");
            printf("------------------------------------\n");
            printf("Digite o valor que deseja sacar ou digite 0 (zero) para sair.\n\n");
            printf("Valor: ");
            
            /*Verifica se a entrada é uma letra ou caractere especial ao invés de um número*/
            if (scanf("%f", &valor_saque) != 1){
                limpaBuffer();
                printf("\n\nLetras e caracteres especiais não são entradas válidas! Pressione ENTER para continuar e insira uma opção válida..");
                getchar();
            } else{
                limpaBuffer();
                
                if (valor_saque == 0){ /*Verifica se há saldo suficiente na conta*/
                    sair_servico = true;

                } else if (valor_saque > saldo){ /*Verifica se o valor inserido para saque é maior que o saldo da conta*/
                    printf("\n\nSeu saldo é insuficiente para esta operação!\nPressione uma tecla para continuar.");
                    getchar();

                } else{/*Realiza a transação de saque*/

                    saldo = saldo - valor_saque;
                    n_transacoes++;
                    extrato[n_transacoes - 1] = valor_saque * (-1); /*insere o valor no vetor que armazena as transações e transforma o valor em negativo para que seja diferenciado o saque do depósito*/

                    printf("\nTransação realizada com sucesso!\n\n");

                    printf("1 - Realizar um novo saque\n");
                    printf("2 - Voltar ao menu inicial\n\n");
                    printf("Escolha: ");
                    scanf("%d", &opcao);
                    limpaBuffer();

                    switch (opcao)
                    {
                        case 1:/* Volta para a tela de saque */                            
                            break;

                        case 2:/* Volta para o menu inicial */     
                            sair_servico = true;
                            break;

                        default:/*Informa que o usuário digitou uma opção inválida */     
                            printf("\n\nEscolha uma opção válida!\n\n");
                    }
                }
            }
        }

        
        
    }
}

void telaSaldo(){
    /* Exibe a tela que mostra o saldo da conta bancária */
    printf("------------------------------------\n");
    printf("        TELA DE SALDO\n");
    printf("------------------------------------\n");
    printf("\n        Saldo: R$ %.2f", saldo);
    printf("\n\nPressione ENTER para sair..");
    getchar();
}

void telaExtrato(){
    /* Exibe tela que mostra o extrato da conta bancária refenrente a sessão atual. */
    printf("------------------------------------\n");
    printf("        TELA DE EXTRATO\n");
    printf("------------------------------------\n");
    printf("Transações realizadas nesta sessão:\n\n");

    if (extrato[0] == 0){
        printf("Não há transações realizadas nesta sessão.\n\n");
    } else {
        for(int i = 0; i < n_transacoes; i++){
            if(extrato[i] != 0){
                if (extrato[i] > 0){
                    printf("%d - Depósito --> R$ %.2f\n", i + 1, extrato[i]);
                } else {
                    printf("%d - Saque    --> R$ %.2f\n", i + 1, -extrato[i]);
                }
                
            }                    
        }
    }
        
    printf("-----------------------------------");
    printf("\nSaldo atual = R$ %.2f", saldo);
    printf("\n\nPressione ENTER para continuar..");
    getchar();
}

int main(void){
    /* Loop que mantém a execução do aplicativo */
    while(!sair_sessao){

        int entrar = telaInicio();

        switch (entrar)
        {
        case 1:/* Tela de autenticação de usuário */
            telaAutenticacao();
            break;
        
        case 2:/* Encerra o aplicativo */            
            system("clear");
            printf("\nSeu atendimento foi finalizado. Até a próxima!\n\n");
            sair_sessao = true;                
            break;

        default: /* Mensagem para entradas inválidas*/
            printf("\nOpção invlálida! Pressione ENTER para continuar.");
            getchar();
            break;
        }
        
        while (autenticacao){ 

            if (telaMenuPrincipal() != 1){ /*Verifica se a entrada é uma letra ou caractere especial*/
                limpaBuffer();/*Limpa o buffer no linux - função similar ao fflush(stdin) no windows*/
                printf("\n\nLetras e caracteres especiais não são entradas válidas! Pressione ENTER para continuar e insira uma opção válida..");
                getchar(); /*faz uma pausa na execução do programa até que o usuário pressione a tecla ENTER*/

            } else {
                limpaBuffer();/*Limpa o buffer*/                        
                system("clear"); /*limpar o terminal no linux - similar ao system("cls") no windows*/
                strcpy(mensagem, ""); /*limpa o texto do vetor*/
                
                switch (servico) /*Escolhe o serviço que quer realizar*/
                {
                    case 1: /* Tela para realizar depósito */
                        telaDeposito();
                        break;

                    case 2:/*Tela para realizar saque */
                        telaSaque();
                        break;

                    case 3:/*Exibe o saldo da conta */
                        telaSaldo();
                        break;

                    case 4:/*Exibe o extrato da sessão */
                        telaExtrato();
                        break;

                    case 5:/* Finaliza a sessão*/
                        
                        printf("\n----------------------------\n");
                        printf("Sessão finalizado. Até logo!\n"); 
                        printf("----------------------------\n\n");
                        printf("pressione ENTER para continuar..");
                        getchar();
                        autenticacao = false;
                        break;

                    default:/*Informa que o usuário digitou uma opção inválida */ 
                        strcpy(mensagem, "Opção inválida!");
                        break;
                }
            }
        }
    }
    return 0;
}
