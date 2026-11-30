#include <stdio.h>
#include <stdlib.h> 
#include <time.h>

#define NOTA_MAX 10

// Protótipo da Struct
struct aluno
{
    float *pnotas;
    unsigned short int qtdNotas;
    float media;
};

// Protótipos das Funções
void calcularMedia(struct aluno *const px);
void exibirAluno(const struct aluno *const px, int numeroAluno);

int main(int argc, char *argv[]) {
    if (argc != 2)
    {
        printf("Uso: %s <quantidade de notas>\n\n", argv[0]);
        return 1;
    }

    int qtd = atoi(argv[1]);
    if (qtd <= 0)
    {
        printf("Erro: A quantidade de notas deve ser maior que zero.\n");
        return 1;
    }

    struct aluno a1, a2;
    a1.qtdNotas = a2.qtdNotas = (unsigned short int)qtd;

    a1.pnotas = malloc(a1.qtdNotas * sizeof(float));
    a2.pnotas = malloc(a2.qtdNotas * sizeof(float));

    if (a1.pnotas == NULL || a2.pnotas == NULL)
    {
        printf("Erro ao alocar memoria.\n");
        free(a1.pnotas);
        free(a2.pnotas);
        return 1;
    }

    srand(time(NULL));
    
    for (int i = 0; i < a1.qtdNotas; i++)
    {
        a1.pnotas[i] = ((float)rand() / RAND_MAX) * NOTA_MAX;
    }

    for (int i = 0; i < a2.qtdNotas; i++)
    {
        a2.pnotas[i] = ((float)rand() / RAND_MAX) * NOTA_MAX;
    }

    calcularMedia(&a1);
    calcularMedia(&a2);

    exibirAluno(&a1, 1);
    exibirAluno(&a2, 2);

    free(a1.pnotas);
    free(a2.pnotas);
    return 0;
}

void calcularMedia(struct aluno *const px) {
    float s = 0;
    for (int i = 0; i < px->qtdNotas; i++)
    {
        s += px->pnotas[i];
    }
    px->media = s / px->qtdNotas;
}

void exibirAluno(const struct aluno *const px, int numeroAluno) {
    printf("Aluno %d - Notas: [ ", numeroAluno);
    for (int i = 0; i < px->qtdNotas; i++)
    {
        printf("%.2f", px->pnotas[i]);
        if (i < px->qtdNotas - 1)
        {
            printf("; ");
        }
    }
    printf(" ] | Media: %.2f\n", px->media);
}
