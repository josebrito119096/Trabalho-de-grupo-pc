#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <time.h>


int ler_quantidade_zonas()
{
	int quantidade_zonas;
	do{
		printf("Insira o número de zonas exploradas no planeta Nova Terra (Máx: 50): ");
		scanf("%d", &quantidade_zonas);                             							// 1. Permita definir o número de zonas exploradas (máximo 50).
		if (quantidade_zonas < 1 || quantidade_zonas > 50) {
			printf("Número de zonas inválido! Introduza um valor entre 1 e 50.\n");
		}
	}while(quantidade_zonas < 1 || quantidade_zonas > 50);
	return quantidade_zonas;
}


int ler_opcao(int minimo, int maximo)
{
	int opcao;
	do{
		printf("Selecione a opção que deseja: ");
		scanf("%d", &opcao);
		if (opcao < minimo || opcao > maximo) {
			printf("Opção inválida! Escolha um valor entre %d e %d.\n", minimo, maximo);
		}
	}while(opcao < minimo || opcao > maximo);
	return opcao;
}

void ler_habitabilidade(int habitabilidade[], int quantidade_zonas, int opcao)
{
	for (int i = 0; i < quantidade_zonas; i++)
	{
		if (opcao == 1)
		{
			do{
				printf("Insira a pontuação da zona %d (Máx: 100): ", (1+i));
				scanf("%d", &habitabilidade[i]);
				if (habitabilidade[i] < 0 || habitabilidade[i] > 100) {
					printf("Pontuação inválida! Introduza um valor entre 0 e 100.\n");
				}
			}while(habitabilidade[i] < 0 || habitabilidade[i] > 100);
		}
		else
		{
			habitabilidade[i] = rand() % 101;
		}
	}
}
void classificar_zonas(int habitabilidade[], int quantidade_zonas, int num_categorias[])
{
	// 1.Inadequadas (0 - 40) 2.Aceitáveis (41 - 60) 3.Favoráveis (61 - 80) 4.Excelentes (81 - 100)
	printf("\n |  Zona  | Habitabilidade |  Classificação |\n");
	for (int i = 0; i < quantidade_zonas; i++)
	{
		printf("     %d          ", (i+1));
		printf("%d", habitabilidade[i]);
		if (habitabilidade[i] <= 40)
		{
			printf("            Inadequada \n");
			num_categorias[0]++;
		}
		else if (habitabilidade[i] <= 60)
		{
			printf("            Aceitável \n");
			num_categorias[1]++;
		}
		else if (habitabilidade[i] <= 80)
		{
			printf("            Favorável \n");
			num_categorias[2]++;
		}
		else
		{
			printf("            Excelente \n");
			num_categorias[3]++;
		}
	}
	printf("\nZonas Inadequadas: %d \n", num_categorias[0]);
	printf("Zonas Aceitáveis: %d \n", num_categorias[1]);
	printf("Zonas Favoráveis: %d \n", num_categorias[2]);
	printf("Zonas Excelentes: %d \n", num_categorias[3]);
}
 
void ordenar_zonas(int habitabilidade[], int quantidade_zonas, int ordem[])
{
	int temp;
	for (int i = 0; i < quantidade_zonas; i++)
	{
		ordem[i] = i;
	}
	for (int i = 0; i < quantidade_zonas - 1; i++)
	{
		for (int j = 0; j < quantidade_zonas - 1 - i; j++)
		{
			if (habitabilidade[ordem[j]] < habitabilidade[ordem[j+1]])
			{
				temp = ordem[j];
				ordem[j] = ordem[j+1];
				ordem[j+1] = aux;
			}
		}
	}
}

void main() 
{
	SetConsoleOutputCP(CP_UTF8);
	
	int quantidade_zonas, opcao, num_categorias[4] = {0, 0, 0, 0};
 
	srand(time(NULL));
 
	printf("«Projeto NOVA TERRA: Seleção de Zonas para Colonização» \n");
	quantidade_zonas = ler_quantidade_zonas();
 
	printf("\n1 - Introduzir pontuações manualmente\n");
	printf("2 - Modo simulação aleatória\n");
	opcao = ler_opcao(1, 2);
 
	int habitabilidade[quantidade_zonas];
	ler_habitabilidade(habitabilidade, quantidade_zonas, opcao);
 
	do{
		printf("\n===== MENU =====\n");
		printf("1 - Ver zonas e classificação\n");
		printf("2 - Simulação de objetivo\n");
		printf("0 - Sair\n");
		opcao = ler_opcao(0, 2);
 
		if (opcao == 1)
		{
			classificar_zonas(habitabilidade, quantidade_zonas, num_categorias);
		}
		else if (opcao == 2)
		{
			simular_objetivo(habitabilidade, quantidade_zonas);
		}
	}while(opcao != 0);
	
}