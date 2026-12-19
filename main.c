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
				ordem[j+1] = temp;
			}
		}
	}
}
 
int selecionar_zonas(int habitabilidade[], int quantidade_zonas, int objetivo, int zonas_escolhidas[], int *pontuacao_total)
{
	int ordem[50], num_escolhidas = 0;
	*pontuacao_total = 0;
 
	ordenar_zonas(habitabilidade, quantidade_zonas, ordem);
 
	for (int i = 0; i < quantidade_zonas && *pontuacao_total < objetivo; i++)
	{
		zonas_escolhidas[num_escolhidas] = ordem[i];
		*pontuacao_total += habitabilidade[ordem[i]];
		num_escolhidas++;
	}
	return num_escolhidas;
}
 
char *estado_missao(int pontuacao_total, int num_escolhidas, int objetivo)
{
	double media;
	if (pontuacao_total < objetivo || num_escolhidas == 0)
	{
		return "Missão Arriscada";
	}
	media = (double)pontuacao_total / num_escolhidas;
	if (media >= 80)
	{
		return "Missão Muito Promissora";
	}
	if (media >= 60)
	{
		return "Missão Promissora";
	}
	return "Missão Arriscada";
}
 
void simular_objetivo(int habitabilidade[], int quantidade_zonas)
{
	int objetivo, zona_num, zonas_escolhidas[50], num_escolhidas, pontuacao_total;
 
	do{
		printf("\nDefina a pontuação total de habitabilidade que pretende atingir: \n");   
		scanf("%d", &objetivo);
		if (objetivo < 1) {
			printf("Objetivo inválido! Introduza um valor positivo.\n");
		}
	}while(objetivo < 1);
 
	num_escolhidas = selecionar_zonas(habitabilidade, quantidade_zonas, objetivo, zonas_escolhidas, &pontuacao_total);
	printf("\nNúmero de zonas necessárias: %d \n", num_escolhidas);
	printf("Zonas selecionadas para colonização: \n");
	for (int i = 0; i < num_escolhidas; i++)
	{
		zona_num = zonas_escolhidas[i] + 1;
		printf("Zona %d - Habitabilidade %d \n", zona_num, habitabilidade[zona_num - 1]);
	}
	printf("Pontuação total obtida: %d \n", pontuacao_total);
	if (pontuacao_total < objetivo)
	{
		printf("Aviso: Não é possível atingir o objetivo.\n");
	}
	printf("Estado global: %s \n", estado_missao(pontuacao_total, num_escolhidas, objetivo));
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