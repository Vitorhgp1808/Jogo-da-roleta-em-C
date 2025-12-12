#include <stdio.h> 
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
void sleep_milliseconds(int ms) {
    Sleep(ms);
}
#else
#include <unistd.h>
#include <time.h>
void sleep_milliseconds(int ms) {
    struct timespec tempo;
    tempo.tv_sec = ms / 1000;
    tempo.tv_nsec = (ms % 1000) * 1000000;
    nanosleep(&tempo, NULL);
}
#endif

#define MAX_RANK 500

#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define CYAN    "\033[1;36m"
#define RESET   "\033[0m"

typedef struct {
    char nome[50];
    int saldo;
} Jogador;

void criarArquivoRankSeNaoExistir() {
    FILE *rankFile = fopen("rank.txt", "r");
    if (rankFile == NULL) {
        rankFile = fopen("rank.txt", "w");
        if (rankFile == NULL) { 
            printf(RED "Erro ao tentar criar o arquivo rank.txt\n" RESET);
            exit(1);
        }
        fclose(rankFile);
    } else {
        fclose(rankFile);
    }
}

void atualizarRank(char nome[], int saldo) {
    FILE *rankFile = fopen("rank.txt", "a+"); 
    if (rankFile == NULL) { 
        printf(RED "Erro ao abrir o arquivo de rank!\n" RESET);
        return;
    }
    fprintf(rankFile, "%s R$ %d\n", nome, saldo);
    fclose(rankFile);
}

void exibirRank() {
    FILE *rankFile = fopen("rank.txt", "r");
    if (rankFile == NULL) {
        printf(RED "Erro ao abrir o arquivo de rank!\n" RESET);
        return;
    }
    Jogador jogadores[MAX_RANK];
    int count = 0;
    char linha[100];

    while (fgets(linha, sizeof(linha), rankFile) && count < MAX_RANK) {
        linha[strcspn(linha, "\n")] = '\0';
        char nomeTemp[50];
        int saldoTemp;
        if (sscanf(linha, "%49[^R] R$ %d", nomeTemp, &saldoTemp) == 2) {
            strcpy(jogadores[count].nome, nomeTemp);
            jogadores[count].saldo = saldoTemp;
            count++;
        }
    }

    fclose(rankFile);

    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (jogadores[j].saldo < jogadores[j + 1].saldo) { 
                Jogador temp = jogadores[j];
                jogadores[j] = jogadores[j + 1];
                jogadores[j + 1] = temp;
            }
        }
    }

    printf("\033[H\033[J");
    printf(CYAN "\n=== Ranking de Jogadores ===\n\n" RESET);
    printf(YELLOW "%-5s %-30s %10s\n" RESET, "Rank", "Nome", "Saldo");
    for (int i = 0; i < count; i++) {
        printf(YELLOW "%-5d %-30s R$ %7d\n" RESET, i + 1, jogadores[i].nome, jogadores[i].saldo);
    }
}

int ehNomeValido(char str[]) {
    int i = 0;
    int temLetra = 0;
    str[strcspn(str, "\n")] = '\0';

    while (str[i] != '\0') {
        if (!isalpha(str[i]) && str[i] != ' ') return 0;
        if (isalpha(str[i])) temLetra = 1;
        i++;
    }
    return temLetra;
}

int ehNumeroValido(char str[]) {
    int i = 0;
    if (str[i] == '-') return 0;
    for (; str[i] != '\0'; i++) {
        if (!isdigit(str[i])) return 0; 
    }
    return 1;
}

int ehSimOuNaoValido(char str[]) {
    str[strcspn(str, "\n")] = '\0';
    return (strlen(str) == 1 && (str[0] == 's' || str[0] == 'S' || str[0] == 'n' || str[0] == 'N'));
}

void animarRoleta(int *resultado) {
    const int roleta[37] = {
        0, 32, 15, 19, 4, 21, 2, 25, 17, 34,
        6, 27, 13, 36, 11, 30, 8, 23, 10, 5,
        24, 16, 33, 1, 20, 14, 31, 9, 22, 18,
        29, 7, 28, 12, 35, 3, 26
    };

    int pos = rand() % 37;
    int giros = 65 + rand() % 20;

    for (int i = 0; i < giros; i++) {
        pos = (pos + 1) % 37;
        int num = roleta[pos];

        char cor[10];
        if (num == 0) strcpy(cor, GREEN);
        else if (num % 2 == 0) strcpy(cor, "\033[1;30m");
        else strcpy(cor, RED);

        printf("\033[H\033[J");
        printf(CYAN "\n=============== 🎰 ROLETA SUPREMA 🎰 ===============\n\n" RESET);
        printf("               ╔════════════════╗\n");
        printf("               ║     %s%2d%s ← 🎯     ║\n", cor, num, RESET);
        printf("               ╚════════════════╝\n");

        printf("              ");
        for (int j = 0; j < 8; j++) {
            int idx = (pos + j) % 37;
            const char *clr = (roleta[idx] == 0) ? GREEN : (roleta[idx] % 2 == 0 ? "\033[1;30m" : RED);
            printf("%s[%2d]%s ", clr, roleta[idx], RESET);
        }

        printf("\n\n          ✨ Tensão aumentando...\n");

        fflush(stdout);
        sleep_milliseconds(35 + (i * 2));
    }

    *resultado = roleta[pos];

    char finalCor[10];
    if (*resultado == 0) strcpy(finalCor, GREEN);
    else if (*resultado % 2 == 0) strcpy(finalCor, "\033[1;30m");
    else strcpy(finalCor, RED);

    printf("\033[H\033[J");
    printf(CYAN "\n\n===================== 🎉 RESULTADO FINAL 🎉 =====================\n" RESET);
    printf("                         🎇🎆🎇🎆🎇🎆🎇\n");
    printf("                    %s███  NÚMERO SORTEADO  ███%s\n", finalCor, RESET);
    printf("                           🎯 %s%2d%s\n", finalCor, *resultado, RESET);

    if (*resultado == 0)
        printf(GREEN "                       🟢 ZERO — PRÊMIO DUPLO!\n" RESET);
    else if (*resultado % 2 == 0)
        printf("\033[1;30m                       ⚫ PAR — Boa escolha!\n" RESET);
    else
        printf(RED "                       🔴 ÍMPAR — Excelente!\n" RESET);

    printf("                         🎇🎆🎇🎆🎇🎆🎇\n");
    printf(CYAN "===============================================================\n\n" RESET);
}

int obterAposta(int saldo) {
    char inputAposta[20];
    int aposta;

    while (1) {
        printf(YELLOW "\n-----------------------------------------\n" RESET);
        printf("Seu saldo atual é: " GREEN "R$ %d\n" RESET, saldo);
        printf("Digite o valor que deseja apostar: R$ ");
        fgets(inputAposta, sizeof(inputAposta), stdin);
        inputAposta[strcspn(inputAposta, "\n")] = '\0';

        if (!ehNumeroValido(inputAposta)) {
            printf(RED "Erro! Você precisa digitar um valor numérico válido.\n" RESET);
            continue;
        }

        aposta = atoi(inputAposta);

        if (aposta <= 0) {
            printf(RED "Erro! Você deve apostar um valor maior que 0.\n" RESET);
            continue;
        }

        if (aposta > saldo) {
            printf(RED "Você não tem saldo suficiente para apostar!\n" RESET);
            continue;
        }

        return aposta;
    }
}

int obterEscolhaAposta() {
    char inputEscolhaAposta[10];
    int escolha;                

    while (1) { 
        printf("\nEscolha sua aposta:\n");
        printf("1 - Apostar em " GREEN "Par\n" RESET);
        printf("2 - Apostar em " YELLOW "Ímpar\n" RESET);
        printf("Digite sua escolha (1 ou 2): ");

        fgets(inputEscolhaAposta, sizeof(inputEscolhaAposta), stdin);
        inputEscolhaAposta[strcspn(inputEscolhaAposta, "\n")] = '\0';

        if (!ehNumeroValido(inputEscolhaAposta)) {
            printf(RED "Erro! Você precisa digitar um valor numérico válido.\n" RESET);
            continue;
        }

        escolha = atoi(inputEscolhaAposta);

        if (escolha == 1 || escolha == 2) 
            return escolha; 

        printf(RED "Opção inválida. Tente novamente.\n" RESET); 
    }
}

int main() {
    int aposta, escolhaAposta, numeroSorteado, saldo = 4000;
    char jogarNovamente[10];
    char nome[50];
    int rankAtualizado = 0;

    srand(time(NULL));
    criarArquivoRankSeNaoExistir();

    printf("\033[H\033[J");
    printf(CYAN "=========================================" RESET "\n");
    printf(CYAN "     🎰 BEM-VINDO À ROLETA DO CASSINO 🎰" RESET "\n");
    printf(CYAN "=========================================" RESET "\n");

    do {
        printf("Digite seu nome: ");
        fgets(nome, sizeof(nome), stdin);
        nome[strcspn(nome, "\n")] = '\0';
        if (!ehNomeValido(nome)) {
            printf(RED "Erro! Você precisa digitar um nome válido.\n" RESET);
        }
    } while (!ehNomeValido(nome));

    do {
        printf("\033[H\033[J");
        aposta = obterAposta(saldo);
        escolhaAposta = obterEscolhaAposta();

        animarRoleta(&numeroSorteado);

        if ((escolhaAposta == 1 && numeroSorteado % 2 == 0) ||
            (escolhaAposta == 2 && numeroSorteado % 2 != 0)) {
            printf(GREEN "🎉 Você acertou!\n" RESET);
            saldo += (aposta * 2);
        } else {
            printf(RED "💥 Você errou. Perdeu a aposta.\n" RESET);
            saldo -= aposta;
        }

        if (saldo <= 0) {
            printf(RED "\nVocê perdeu todo o seu saldo. Fim de jogo!\n" RESET);
            atualizarRank(nome, 0);
            rankAtualizado = 1;
            break;
        }

        do {
            printf("Deseja jogar novamente? (s/n): ");
            fgets(jogarNovamente, sizeof(jogarNovamente), stdin);
            if (!ehSimOuNaoValido(jogarNovamente)) {
                printf(RED "Erro! Você precisa digitar um valor válido.\n" RESET);
            }
        } while (!ehSimOuNaoValido(jogarNovamente));

    } while (strcmp(jogarNovamente, "s") == 0 || strcmp(jogarNovamente, "S") == 0);

    if (!rankAtualizado)
        atualizarRank(nome, saldo);

    exibirRank(); 
    printf(CYAN "\nObrigado por jogar! Até a próxima.\n" RESET);
    return 0;
}
