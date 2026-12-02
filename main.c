#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979

void obterVetor(double *vetorP, int espaco, char nome) {
    for (int i = 0; i < 3; i++) {
        *(vetorP + i) = 0;
    }

    printf("Insira as componentes do vetor %c:\n", nome);
    for (int i = 0; i < espaco; i++) {
        printf("Componente %c: ", "xyz"[i]);
        scanf("%lf", (vetorP + i));
    }
}

void listarVetor(double *vetorP, int espaco) {
    printf("(");
    for (int i = 0; i < espaco; i++) {
        printf("%.2f", *(vetorP + i));
        if (i < espaco - 1) {
            printf(", ");
        }
    }
    printf(")\n");
}

void somarVetores(double *vetorP1, double *vetorP2, double *resultadoP) {
    for (int i = 0; i < 3; i++) {
        *(resultadoP + i) = *(vetorP1 + i) + *(vetorP2 + i);
    }
}

void multiplicarPorEscalar(double *vetorP, double escalar, double *resultadoP) {
    for (int i = 0; i < 3; i++) {
        *(resultadoP + i) = *(vetorP + i) * escalar;
    }
}

double produtoEscalar(double *vetorP1, double *vetorP2) {
    double soma = 0;

    for (int i = 0; i < 3; i++) {
        soma = soma + *(vetorP1 + i) * *(vetorP2 + i);
    }

    return soma;
}

void produtoVetorial(double *vetorP1, double *vetorP2, double *resultadoP) {
    /* u = (x1, y1, z1)  v = (x2, y2, z2) */
    /* i: (y1*z2 - y2*z1)   j: -(x1*z2 - x2*z1)   k: (x1*y2 - x2*y1) */
    *(resultadoP + 0) = *(vetorP1 + 1) * *(vetorP2 + 2) - *(vetorP2 + 1) * *(vetorP1 + 2);
    *(resultadoP + 1) = 0 - (*(vetorP1 + 0) * *(vetorP2 + 2) - *(vetorP2 + 0) * *(vetorP1 + 2));
    *(resultadoP + 2) = *(vetorP1 + 0) * *(vetorP2 + 1) - *(vetorP2 + 0) * *(vetorP1 + 1);
}

double produtoMisto(double *vetorP1, double *vetorP2, double *vetorP3) {
    /* determinante com linhas u, v, w, expandido pela 1a linha */
    double parte1 = *(vetorP2 + 1) * *(vetorP3 + 2) - *(vetorP3 + 1) * *(vetorP2 + 2);
    double parte2 = *(vetorP2 + 0) * *(vetorP3 + 2) - *(vetorP3 + 0) * *(vetorP2 + 2);
    double parte3 = *(vetorP2 + 0) * *(vetorP3 + 1) - *(vetorP3 + 0) * *(vetorP2 + 1);

    return *(vetorP1 + 0) * parte1 - *(vetorP1 + 1) * parte2 + *(vetorP1 + 2) * parte3;
}

double modulo(double *vetorP) {
    return sqrt(produtoEscalar(vetorP, vetorP));
}

/* angulo em graus entre dois vetores (-1 se algum for nulo) */
double anguloGraus(double *vetorP1, double *vetorP2) {
    double n1 = modulo(vetorP1);
    double n2 = modulo(vetorP2);
    double cosseno;

    if (n1 == 0 || n2 == 0) {
        return -1;
    }

    cosseno = produtoEscalar(vetorP1, vetorP2) / (n1 * n2);

    if (cosseno > 1) cosseno = 1;
    if (cosseno < -1) cosseno = -1;

    return acos(cosseno) * 180.0 / PI;
}

/* aplicacao na computacao: iluminacao de um triangulo (computacao grafica) */
void aplicacaoComputacao(void) {
    double a[3], b[3], c[3], luz[3];
    double ab[3], ac[3], normal[3];
    double brilho;

    printf("\n--- COMPUTACAO GRAFICA: ILUMINACAO DE UM TRIANGULO ---\n");
    obterVetor(a, 3, 'A');
    obterVetor(b, 3, 'B');
    obterVetor(c, 3, 'C');
    printf("Vetor da superficie para a luz:\n");
    obterVetor(luz, 3, 'L');

    for (int i = 0; i < 3; i++) {
        ab[i] = b[i] - a[i];
        ac[i] = c[i] - a[i];
    }
    produtoVetorial(ab, ac, normal);

    printf("\nAB = B - A = ");
    listarVetor(ab, 3);
    printf("AC = C - A = ");
    listarVetor(ac, 3);
    printf("Normal N = AB x AC = ");
    listarVetor(normal, 3);
    printf("Area do triangulo = |N| / 2 = %.2f\n", modulo(normal) / 2);

    if (modulo(normal) == 0 || modulo(luz) == 0) {
        printf("Triangulo degenerado ou luz nula.\n");
    } else {
        brilho = produtoEscalar(normal, luz) / (modulo(normal) * modulo(luz));
        if (brilho < 0) {
            brilho = 0;
        }
        printf("Brilho = max(0, N.L / (|N||L|)) = %.2f (0 = escuro, 1 = claro)\n", brilho);
        printf("Tom de cinza (0 a 255) = %d\n", (int) (brilho * 255));
    }
}

int main()
{
    int opcao = -1;
    int espaco = 0;
    int cadU = 0, cadV = 0, cadW = 0;
    int quantidade;
    double u[3], v[3], w[3], resultado[3], temp1[3], temp2[3];
    double escalar, valor, ang;
    double p1[3], p2[3];

    while (opcao != 0) {
        printf("\n=== CALCULADORA VETORIAL ===\n"
               "1  - Escolher o espaco (R2 ou R3)\n"
               "2  - Cadastrar vetores (u, v, w)\n"
               "3  - Adicao: u + v\n"
               "4  - Multiplicacao de u por escalar\n"
               "5  - Produto escalar e Angulo entre u e v\n"
               "6  - Produto vetorial: u x v\n"
               "7  - Produto misto: [u, v, w]\n"
               "8  - Vetor unitario de u e teste de vetor nulo\n"
               "9  - Vetor Deslocamento\n"
               "10 - Aplicacao na computacao\n"
               "0  - Sair\n"
               "opcao --> ");
        scanf("%d", &opcao);

        if (opcao >= 2 && opcao <= 11 && espaco == 0) {
            printf("\nEscolha primeiro o espaco (opcao 1).\n");
            continue;
        }

        switch (opcao) {
            case 1:
                do {
                    printf("Escolha o espaco (2 = R2 / 3 = R3): ");
                    scanf("%d", &espaco);
                } while (espaco != 2 && espaco != 3);
                cadU = 0;
                cadV = 0;
                cadW = 0;
            break;

            case 2:
                do {
                    printf("Quantos vetores deseja cadastrar (1 a 3)? ");
                    scanf("%d", &quantidade);
                } while (quantidade < 1 || quantidade > 3);

                cadU = 0;
                cadV = 0;
                cadW = 0;

                obterVetor(u, espaco, 'u');
                cadU = 1;

                if (quantidade >= 2) {
                    obterVetor(v, espaco, 'v');
                    cadV = 1;
                }
                if (quantidade == 3) {
                    obterVetor(w, espaco, 'w');
                    cadW = 1;
                }

                printf("\nVetores cadastrados:\n");
                printf("u = ");
                listarVetor(u, espaco);
                if (cadV) {
                    printf("v = ");
                    listarVetor(v, espaco);
                }
                if (cadW) {
                    printf("w = ");
                    listarVetor(w, espaco);
                }
            break;

            case 3:
                if (!cadU || !cadV) {
                    printf("\nCadastre u e v antes.\n");
                } else {
                    somarVetores(u, v, resultado);
                    printf("\nu + v = ");
                    for (int i = 0; i < espaco; i++) {
                        printf("%.2f + %.2f", u[i], v[i]);
                        if (i < espaco - 1) printf(", ");
                    }
                    printf(" = ");
                    listarVetor(resultado, espaco);
                    printf("Geometria: regra do paralelogramo - u + v e a diagonal\n"
                           "do paralelogramo formado por u e v.\n");
                }
            break;

            case 4:
                if (!cadU) {
                    printf("\nCadastre u antes.\n");
                } else {
                    printf("Insira o valor do escalar: ");
                    scanf("%lf", &escalar);
                    multiplicarPorEscalar(u, escalar, resultado);
                    printf("\n%.2f * u = ", escalar);
                    listarVetor(resultado, espaco);
                    printf("|%.2f * u| = %.2f\n", escalar, modulo(resultado));
                }
            break;

            case 5:
                if (!cadU || !cadV) {
                    printf("\nCadastre u e v antes.\n");
                } else {
                    valor = produtoEscalar(u, v);
                    printf("\nu . v = ");
                    for (int i = 0; i < espaco; i++) {
                        printf("(%.2f * %.2f)", u[i], v[i]);
                        if (i < espaco - 1) printf(" + ");
                    }
                    printf(" = %.2f\n", valor);

                    ang = anguloGraus(u, v);
                    if (ang < 0) {
                        printf("Angulo indefinido (vetor nulo).\n");
                    } else {
                        printf("cos(theta) = u.v / (|u||v|) -> theta = %.2f graus\n", ang);
                    }
                }
            break;

            case 6:
                if (!cadU || !cadV) {
                    printf("\nCadastre u e v antes.\n");
                } else {
                    produtoVetorial(u, v, resultado);
                    printf("\n          |    i        j        k   |\n");
                    printf("u x v =   | %7.2f  %7.2f  %7.2f |\n", u[0], u[1], u[2]);
                    printf("          | %7.2f  %7.2f  %7.2f |\n", v[0], v[1], v[2]);
                    printf("\nu x v = (%.2f - %.2f) i - (%.2f - %.2f) j + (%.2f - %.2f) k\n",
                           u[1] * v[2], v[1] * u[2], u[0] * v[2], v[0] * u[2], u[0] * v[1], v[0] * u[1]);
                    printf("u x v = ");
                    listarVetor(resultado, 3);
                    printf("Geometria: u x v sera perpendicular a u e a v.\n");
                    printf("|u x v| = %.2f = area do paralelogramo formado por u e v.\n", modulo(resultado));
                }
            break;

            case 7:
                if (espaco != 3) {
                    printf("\nO produto misto so esta definido em R3.\n");
                } else if (!cadU || !cadV || !cadW) {
                    printf("\nCadastre u, v e w antes.\n");
                } else {
                    valor = produtoMisto(u, v, w);
                    printf("\n            |    x        y        z   |\n");
                    printf("[u,v,w] =   | %7.2f  %7.2f  %7.2f |\n", u[0], u[1], u[2]);
                    printf("            | %7.2f  %7.2f  %7.2f |\n", v[0], v[1], v[2]);
                    printf("            | %7.2f  %7.2f  %7.2f |\n", w[0], w[1], w[2]);
                    printf("\n[u,v,w] = %.2f * (%.2f - %.2f) - %.2f * (%.2f - %.2f) + %.2f * (%.2f - %.2f)\n",
                           u[0], v[1] * w[2], w[1] * v[2],
                           u[1], v[0] * w[2], w[0] * v[2],
                           u[2], v[0] * w[1], w[0] * v[1]);
                    printf("[u,v,w] = %.2f\n", valor);
                    printf("Geometria: |[u, v, w]| = %.2f = volume do paralelepipedo.\n", fabs(valor));
                    if (valor == 0) {
                        printf("Resultado nulo: u, v e w sao coplanares.\n");
                    }
                }
            break;

            case 8:
                if (!cadU) {
                    printf("\nCadastre u antes.\n");
                } else if (modulo(u) == 0) {
                    printf("\nu e o vetor nulo (nao tem vetor unitario).\n");
                } else {
                    multiplicarPorEscalar(u, 1 / modulo(u), resultado);
                    printf("\n|u| = %.2f\n", modulo(u));
                    printf("Vetor unitario u/|u| = ");
                    listarVetor(resultado, espaco);
                    printf("Conferindo: |u/|u|| = %.2f\n", modulo(resultado));
                }
            break;

            case 9:
                printf("\n");
                obterVetor(p1, espaco, 'A');
                obterVetor(p2, espaco, 'B');
                multiplicarPorEscalar(p1, -1, temp1);
                somarVetores(p2, temp1, resultado);
                printf("\nAB = B - A = ");
                listarVetor(resultado, espaco);
                printf("|AB| = %.2f (distancia entre A e B)\n", modulo(resultado));
            break;

            case 10:
                aplicacaoComputacao();
            break;

            case 0:
                printf("\nFim do programa. Ate depois!\n");
            break;

            default:
                printf("\nOpcao invalida. Tente novamente.\n");
        }
    }

    return 0;
}
