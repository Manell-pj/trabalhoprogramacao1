//includes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

//variaveis globais
bool jogar = true;
int linhas, colunas = 0;
char matriz_cartas[26][8] = {
    "A♥",
    "2♥",
    "3♥",
    "4♥",
    "5♥",
    "6♥",
    "7♥",
    "8♥",
    "9♥",
    "10♥",
    "J♥",
    "Q♥",
    "K♥",
    "A♠",
    "2♠",
    "3♠",
    "4♠",
    "5♠",
    "6♠",
    "7♠",
    "8♠",
    "9♠",
    "10♠",
    "J♠",
    "Q♠",
    "K♠"
};



//olá bbs, é o manel! Basicamente o que falta fazer é:
// 1 - Pedir o nome dos jogadores
// 2 - Fazer todo o trabalho das jogadas (o que eu tinha pensado era "João joga: (depois as merdas das jogadas), Maria joga: (mesme merda)")
// 3 - Contar a pontuação
// 4 - Guardar as jogadas anteriores
// 5 - Fazer uns spritezinhos e melhorar o jogo po 20
// 6 - Por fim, temos de entrar em call e fazer o relatório do jogo.




//poaifpaifpaifpoaipfoaipfai pila bem gorda


//função esconder tabuleiro / mostrar corretamente o tabuleiro no terminal
void esconder_tab(int linhas, int colunas) {
    for (int l = 0; l < linhas; l++) {
        for (int c = 0; c < colunas; c++) {
            printf("+-------");
        }
        printf("+\n");

        for (int c = 0; c < colunas; c++) {
            printf("|   ?   ");
        }
        printf("|\n");
    }

    for (int c = 0; c < colunas; c++) {
        printf("+-------");
    }
    printf("+\n");
}



//função criar tabuleiro
int criar_tab(int linhas,int colunas, char tabuleiro[linhas][colunas][8]){
    //variáveis
    int total = linhas*colunas;
    int num_pares = total/2;
    char pares [num_pares][2][8];
    int ocupada [linhas][colunas];

    //definir todas as casas da matriz ocupada para 0 (o burropilot mandou)
    for (int l = 0; l < linhas; l++) {
        for (int c = 0; c < colunas; c++) {
            ocupada[l][c] = 0;
        }
    }


    //preencher a matriz pares com números aleatórios da matriz_cartas de 1 a 26
    for (int i = 0;i < num_pares;i++) {
        int randpar;
        int repetida = 1;

        while (repetida) {
            randpar = rand() % 26;
            repetida = 0;

            // mão repete pares se houver diferentes
            if (i < 26) {
                for (int j = 0; j < i; j++) {
                    if (strcmp(matriz_cartas[randpar], pares[j][0]) == 0) {
                        repetida = 1;
                        break;
                    }
                }
            }
        }

        strcpy(pares[i][0], matriz_cartas[randpar]);
        strcpy(pares[i][1], matriz_cartas[randpar]);
    }

    // Colocar cada carta numa casa aleatória vazia
    for (int i = 0;i < num_pares;i++) {
        for (int carta = 0;carta < 2;carta++) {
            int l = rand() % linhas;
            int c = rand() % colunas;

            while (ocupada[l][c]) {
                l = rand() % linhas;
                c = rand() % colunas;
            }

            strcpy(tabuleiro[l][c], pares[i][carta]);
            ocupada[l][c] = 1;
        }
    }

    // Mostrar o tabuleiro
    //for (int l = 0; l < linhas; l++) {
        //for (int c = 0; c < colunas; c++) {
            //printf("%-8s", tabuleiro[l][c]);
        //}
        //printf("\n");
    //}
    return 0;
}




//função main
int main(void){
    //variaveis
    int op = 0;
    int op2 = 0;
    
    srand((unsigned) time(NULL));



    //jogo
    while (jogar == true){
        //menu
        printf("----------Opções----------\n");
        printf("1 - Jogar (dois jogadores)\n");
        printf("2 - Sair :(\n");

        //scan de opção do menu
        scanf("%d", & op);  

        //verificação da opção
        while (op != 1 && op != 2){
            printf("Deve escolher uma das opções apresentadas\n");
            scanf("%d", & op);
        }
        //se opção 1
        if (op == 1){
            //menu de opções de jogo
            printf("----------Opções de Jogo----------\n");
            printf("1 - Criar tabuleiro\n");
            printf("2 - Utilizar tabuleiro predefinido (4x5)\n");
            printf("3 - Voltar Atrás \n");
            
            //scan da opção
            scanf("%d", & op2);
            
            //verificação da opção
            while (op2 != 1 && op2 != 2 && op2 != 3){
                printf("Deve escolher uma das opções apresentadas\n");
                scanf("%d", & op2);
            }
            //se opção de jogo 1
            if (op2 == 1){
                //perguntar tamnho do tabuleiro
                printf("Digite o tamanho do tabuleiro (exemplo: 5x5)\n");
                if (scanf("%dx%d", &linhas, &colunas) == 2){
                    printf("Tabuleiro escolhido: %d linhas por %d colunas\n", linhas, colunas);
                    char tabuleiro[linhas][colunas][8];
                    //criar tabuleiro com o tamnho esoclhido
                    criar_tab(linhas,colunas, tabuleiro);
                    esconder_tab(linhas, colunas);

                }
                //esta porra não tá a funcionar, odeio c
                else {
                    printf("Formato inválido, por favor utilize 4x4\n");
                    linhas = 0;
                    colunas = 0;
                    continue;
                }
            }
            //se opção de jogo 2
            else if (op2 == 2){
                //gerar tabuleiro 4x5
            }
            //se opção de jogo 3
            else {
                continue;
            }
        }
        //se opção 2
        else {
            jogar = false;
        }

    }
    return 0;
}