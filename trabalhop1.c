//includes bruh
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>
#include <ctype.h>

//variaveis globais
bool jogar = true;
int linhas, colunas = 0,op = 0;
char player1[50],player2[50];

void jogar_partida(int linhas, int colunas, char tabuleiro[linhas][colunas][8],
                   int revelada[linhas][colunas], int vez, int pontos1,
                   int pontos2, int pares);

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
    // 5 - Fazer uns spritezinhos e melhorar o jogo po 20
    // 6 - Por fim, temos de entrar em call e fazer o relatório do jogo.
    //1 - Pedir o nome dos jogadores

void player_name()
{
    int c;

    // Limpa o \n deixado pelo scanf anterior
    while ((c = getchar()) != '\n' && c != EOF);

    while (1)
    {
        printf("Nome do Jogador 1 (sem espacos): ");

        // fgets guarda o texto escrito pelo utilizador em player1
        if (fgets(player1, sizeof(player1), stdin) == NULL)
            continue;

        // Substitui o Enter (\n) pelo fim da string (\0)
        player1[strcspn(player1, "\n")] = '\0';

        // Verifica se o nome está vazio
        if (player1[0] == '\0') {
            printf("Erro: o nome nao pode estar vazio. Tente novamente.\n");
        }
        // Verifica se contém espaços
        else if (strchr(player1, ' ') != NULL) {
            printf("Erro: o nome nao pode conter espacos. Tente novamente.\n");
        }
        // Nome válido: sai deste ciclo
        else {
            break;
        }
    }

    while (1)
    {
        printf("Nome do Jogador 2 (sem espacos): ");

        // Guarda o texto introduzido em player2
        if (fgets(player2, sizeof(player2), stdin) == NULL)
            continue;

        // Remove o Enter do fim do nome
        player2[strcspn(player2, "\n")] = '\0';

        // Verifica se o nome está vazio
        if (player2[0] == '\0') {
            printf("Erro: o nome nao pode estar vazio. Tente novamente.\n");
        }
        // Verifica se contém espaços
        else if (strchr(player2, ' ') != NULL) {
            printf("Erro: o nome nao pode conter espacos. Tente novamente.\n");
        }
        // Nome válido: sai deste ciclo
        else {
            break;
        }
    }

    // Mostra os dois nomes introduzidos
    printf("Jogadores: %s e %s\n", player1, player2);
}

void ler_jogo()
{
    FILE *ficheiro = fopen("partida_guardada.txt", "r");
    if (ficheiro == NULL) {
        printf("Nao existe nenhuma partida guardada em partida_guardada.txt.\n");
        return;
    }

    int l_arq = 0, c_arq = 0;
    int vez = 1, pontos1 = 0, pontos2 = 0, pares = 0;

    if (fscanf(ficheiro, "%d %d\n", &l_arq, &c_arq) != 2 ||
        l_arq <= 0 || c_arq <= 0 || l_arq > 26 || (l_arq * c_arq) % 2 != 0) {
        printf("Erro: cabecalho do ficheiro invalido ou corrompido.\n");
        fclose(ficheiro);
        return;
    }

    if (fgets(player1, sizeof(player1), ficheiro) == NULL ||
        fgets(player2, sizeof(player2), ficheiro) == NULL) {
        printf("Erro ao ler os nomes dos jogadores.\n");
        fclose(ficheiro);
        return;
    }
    player1[strcspn(player1, "\n")] = '\0';
    player2[strcspn(player2, "\n")] = '\0';

    if (fscanf(ficheiro, "%d", &vez) != 1 || (vez != 1 && vez != 2) ||
        fscanf(ficheiro, "%d %d", &pontos1, &pontos2) != 2 ||
        fscanf(ficheiro, "%d", &pares) != 1) {
        printf("Erro ao ler o estado da partida.\n");
        fclose(ficheiro);
        return;
    }

    int revelada[l_arq][c_arq];
    char tabuleiro[l_arq][c_arq][8];

    for (int l = 0; l < l_arq; l++) {
        for (int c = 0; c < c_arq; c++) {
            if (fscanf(ficheiro, "%d", &revelada[l][c]) != 1) {
                printf("Erro ao ler o estado das cartas reveladas.\n");
                fclose(ficheiro);
                return;
            }
        }
    }

    for (int i = 0; i < l_arq * c_arq; i++) {
        int l = -1, c = -1;
        char carta[8];

        if (fscanf(ficheiro, "%d %d %7s", &l, &c, carta) != 3 ||
            l < 0 || l >= l_arq || c < 0 || c >= c_arq) {
            printf("Erro ao ler as cartas do tabuleiro.\n");
            fclose(ficheiro);
            return;
        }
        strcpy(tabuleiro[l][c], carta);
    }

    fclose(ficheiro);

    linhas = l_arq;
    colunas = c_arq;

    printf("Partida carregada! %s vs %s (%dx%d)\n", player1, player2, linhas, colunas);
    jogar_partida(linhas, colunas, tabuleiro, revelada, vez, pontos1, pontos2, pares);
}

void guardar_jogo(int linhas, int colunas, char tabuleiro[linhas][colunas][8],int revelada[linhas][colunas], int vez, int pontos1, int pontos2, int pares)
{
    // Abre o ficheiro em modo de escrita ("w")
    FILE *ficheiro = fopen("partida_guardada.txt", "w");

    if (ficheiro == NULL) {
        printf("Erro ao guardar o jogo!\n");
        return;
    }

    // Guarda o tamanho, os nomes e o estado da partida
    fprintf(ficheiro, "%d %d\n", linhas, colunas);
    fprintf(ficheiro, "%s\n", player1);
    fprintf(ficheiro, "%s\n", player2);
    fprintf(ficheiro, "%d\n", vez);
    fprintf(ficheiro, "%d %d\n", pontos1, pontos2);
    fprintf(ficheiro, "%d\n", pares);

    // Guarda quais cartas estão abertas
    for (int l = 0; l < linhas; l++) {
        for (int c = 0; c < colunas; c++) {
            fprintf(ficheiro, "%d ", revelada[l][c]);
        }
        fprintf(ficheiro, "\n");
    }

    // Guarda a posição e o valor de cada carta
    for (int l = 0; l < linhas; l++) {
        for (int c = 0; c < colunas; c++) {
            fprintf(ficheiro, "%d %d %s\n", l, c, tabuleiro[l][c]);
        }
    }

    fclose(ficheiro);
    printf("Jogo guardado em partida_guardada.txt!\n");
    
}

//função criar tabuleiro
int criar_tab(int linhas,int colunas, char tabuleiro[linhas][colunas][8])
{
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

// l1/c1 e l2/c2 indicam as duas cartas escolhidas nesta jogada.                                
void mostrar_tabuleiro(int linhas, int colunas, char tabuleiro[linhas][colunas][8],int revelada[linhas][colunas],int l1, int c1, int l2, int c2) 
{
    printf("\n\n\n\n\n\n\n");

    printf("        ");
    for (int c = 0; c < colunas; c++) {
        printf("    %d   ", c + 1);
    }
    printf("\n");

    for (int l = 0; l < linhas; l++) {
        printf("        ");
        for (int c = 0; c < colunas; c++) {
            printf("+-------");
        }
        printf("+\n");

        printf("  %c     ", 'A' + l);

        for (int c = 0; c < colunas; c++) {
            if (revelada[l][c] ||
                (l == l1 && c == c1) ||
                (l == l2 && c == c2)) {
                printf("|%-7s", tabuleiro[l][c]);
            } else {
                printf("|   ?   ");
            }
        }
        printf("|\n");
    }

    printf("        ");
    for (int c = 0; c < colunas; c++) {
        printf("+-------");
    }
    printf("+\n");
}

void jogar_partida(int linhas, int colunas, char tabuleiro[linhas][colunas][8],
                   int revelada[linhas][colunas], int vez, int pontos1,
                   int pontos2, int pares) {
    int total_pares = (linhas * colunas) / 2;
    int x;

    mostrar_tabuleiro(linhas, colunas, tabuleiro, revelada, -1, -1, -1, -1);

    while (pares < total_pares) 
    {
        const char *jogador = (vez == 1) ? player1 : player2;
        int l1 = -1, c1 = -1;
        int l2 = -1, c2 = -1;
        char letra;
        int numero;
        //Menu

        printf("\n----------%s----------\n",player1);
        printf("1 - Escolher cartas\n");
        printf("2 - Guardar jogo para depois\n");
        
        while (scanf("%d", &op) != 1 || (op != 1 && op != 2)) 
        {
            printf("Deve escolher uma das opções apresentadas\n");
            while ((x = getchar()) != '\n' && x != EOF);
        }

        if(op==1)
        {
            // Ler a primeira carta
            while (1) 
            {
                printf("\n%s - 1a carta (ex: A 1): ", jogador);

                if (scanf(" %c%d", &letra, &numero) != 2) {
                    printf("Formato invalido! Usa uma letra e um numero (ex: A 1).\n");

                    int x;
                    while ((x = getchar()) != '\n' && x != EOF);
                    continue;
                }

                letra = (char)toupper((unsigned char)letra);

                if (letra < 'A' || letra >= 'A' + linhas) {
                    printf("Linha fora dos limites! Tenta outra vez.\n");
                    continue;
                }

                if (numero < 1 || numero > colunas) {
                    printf("Coluna fora dos limites! Tenta outra vez.\n");
                    continue;
                }

                l1 = letra - 'A';
                c1 = numero - 1;

                if (revelada[l1][c1]) {
                    printf("Essa carta ja esta aberta! Tenta outra vez.\n");
                    continue;
                }

                mostrar_tabuleiro(linhas, colunas, tabuleiro, revelada, l1, c1, -1, -1);

                break;
            }

            // Ler a segunda carta
            while (1) 
            {
                printf("%s - 2a carta (ex: A 2): ", jogador);

                if (scanf(" %c%d", &letra, &numero) != 2) {
                    printf("Formato invalido! Usa uma letra e um numero (ex: A 2).\n");

                    // Limpa a entrada invalida
                    int x;
                    while ((x = getchar()) != '\n' && x != EOF);
                    continue;
                }

                letra = (char)toupper((unsigned char)letra);

                if (letra < 'A' || letra >= 'A' + linhas) {
                    printf("Linha fora dos limites! Tenta outra vez.\n");
                    continue;
                }

                if (numero < 1 || numero > colunas) {
                    printf("Coluna fora dos limites! Tenta outra vez.\n");
                    continue;
                }

                l2 = letra - 'A';
                c2 = numero - 1;

                if (revelada[l2][c2]) {
                    printf("Essa carta ja esta aberta! Tenta outra vez.\n");
                    continue;
                }

                if (l2 == l1 && c2 == c1) {
                    printf("Nao podes escolher a mesma carta duas vezes! Tenta outra vez.\n");
                    continue;
                }

                mostrar_tabuleiro(linhas, colunas, tabuleiro, revelada, l1, c1, l2, c2);

                break;
            }

            printf("Cartas: %s e %s\n", tabuleiro[l1][c1], tabuleiro[l2][c2]);

            if (strcmp(tabuleiro[l1][c1], tabuleiro[l2][c2]) == 0) 
            {
                printf("Par!\n");

                // Pares acertados ficam permanentemente visiveis
                revelada[l1][c1] = 1;
                revelada[l2][c2] = 1;
                pares++;

                if (vez == 1) pontos1++;
                else pontos2++;

                mostrar_tabuleiro(linhas, colunas, tabuleiro, revelada, -1, -1, -1, -1);
            } 
            else 
            {
                printf("Falhou! Passa a vez.\n");

                int c;
                while ((c = getchar()) != '\n' && c != EOF);

                printf("Prima Enter para passar a vez a %s...", (vez == 1) ? player2 : player1);

                // Aguarda um Enter real
                getchar();

                vez = (vez == 1) ? 2 : 1;

                // A consola limpa e as cartas falhadas voltam a '?'
                mostrar_tabuleiro(linhas, colunas, tabuleiro, revelada, -1, -1, -1, -1);
            }

            
        }
        else if (op==2)
        {
            guardar_jogo(linhas, colunas, tabuleiro, revelada, vez, pontos1, pontos2, pares);
            break;
        }

        
        
    }
    if (op!=2)
    {
        printf("\nFim do jogo!\n");
        printf("%s: %d pares | %s: %d pares\n", player1, pontos1, player2, pontos2);

        if (pontos1 > pontos2) printf("Vencedor: %s\n", player1);
        else if (pontos2 > pontos1) printf("Vencedor: %s\n", player2);
        else printf("Empate!\n");
    }
    
}

//função main
int main(void) {
    // variáveis
    int op2 = 0;
    int x; // variável auxiliar para limpar o buffer

    srand((unsigned) time(NULL));

    // jogo
    while (jogar == true) {
        // menu
        printf("\n----------Opções----------\n");
        printf("1 - Jogar (dois jogadores)\n");
        printf("2 - Carregar Jogo\n");
        printf("3 - Sair :(\n");

        // scan e verificação da opção do menu
        while (scanf("%d", &op) != 1 || (op != 1 && op != 2 && op !=3)) {
            printf("Deve escolher uma das opções apresentadas\n");
            while ((x = getchar()) != '\n' && x != EOF);
        }

        // se opção 1
        if (op == 1) {
            player_name();

            // menu de opções de jogo
            printf("\n----------Opções de Jogo----------\n");
            printf("1 - Criar tabuleiro\n");
            printf("2 - Utilizar tabuleiro predefinido (4x5)\n");
            printf("3 - Voltar Atrás \n");

            // scan e verificação da opção
            while (scanf("%d", &op2) != 1 || (op2 != 1 && op2 != 2 && op2 != 3)) {
                printf("Deve escolher uma das opções apresentadas\n");
                while ((x = getchar()) != '\n' && x != EOF);
            }

            // se opção de jogo 1
            if (op2 == 1) {
                // perguntar tamanho do tabuleiro
                printf("Digite o tamanho do tabuleiro (exemplo: 4x5)\n");

                if (scanf("%dx%d", &linhas, &colunas) == 2) {
                    while ((x = getchar()) != '\n' && x != EOF); // limpa o Enter

                    if (linhas <= 0 || colunas <= 0 || (linhas * colunas) % 2 != 0) {
                        printf("Tamanho inválido! O total de cartas tem de ser par.\n");
                        linhas = 0;
                        colunas = 0;
                        continue;
                    }

                    printf("Tabuleiro escolhido: %d linhas por %d colunas\n", linhas, colunas);
                    char tabuleiro[linhas][colunas][8];
                    int revelada[linhas][colunas];
                    // criar tabuleiro com o tamanho escolhido
                    criar_tab(linhas, colunas, tabuleiro);
                    for (int l = 0; l < linhas; l++) {
                        for (int c = 0; c < colunas; c++) {
                            revelada[l][c] = 0;
                        }
                    }
                    jogar_partida(linhas, colunas, tabuleiro, revelada, 1, 0, 0, 0);
                }
                else {
                    printf("Formato inválido, por favor utilize 4x5\n");
                    while ((x = getchar()) != '\n' && x != EOF); // limpa o lixo que ficou preso
                    linhas = 0;
                    colunas = 0;
                    continue;
                }
            }
            // se opção de jogo 2
            else if (op2 == 2) {
                linhas = 4;
                colunas = 5;
                char tabuleiro[linhas][colunas][8];// cria tabuleiro com as medidas 4x5
                int revelada[linhas][colunas];
                criar_tab(linhas, colunas, tabuleiro);
                for (int l = 0; l < linhas; l++) {
                    for (int c = 0; c < colunas; c++) {
                        revelada[l][c] = 0;
                    }
                }
                jogar_partida(linhas, colunas, tabuleiro, revelada, 1, 0, 0, 0);
            }
            // se opção de jogo 3
            else {
                continue;
            }
        }
        // se opção 2
        else if (op == 2){
           ler_jogo();
        }
        else
        {
            jogar = false;
        }
    }

    return 0;
}
