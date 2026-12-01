#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <time.h>



int main() 
{
	SetConsoleOutputCP(CP_UTF8);
	
	int quantidade_zonas, zona_num, opcao, objetivo;
	
	printf("«Projeto NOVA TERRA: Seleção de Zonas para Colonização» \n Insira o número de zonas exploradas no planeta Nova Terra (Máx: 50): ");
	
	scanf("%d", &quantidade_zonas); // 1. Permita definir o número de zonas exploradas (máximo 50).
	int habitabilidade[quantidade_zonas], num_categorias[4];	// 1.Inadequadas (0 - 40) 2.Aceitáveis( 41 - 60) 3.Favoráveis(61 - 80)  4.Excelentes( 81 - 100) 
	
	for (int i = 0; i < quantidade_zonas; i++) // 2. Permita introduzir a pontuação de habitabilidade de cada zona.
	{
		printf("Insira a pontuação da zona %d (Máx: 100): ", (1+i));
		scanf("%d", &habitabilidade[i]);
	}
	
	
	
	printf("\n |  Zona  | Habitabilidade |  Classificação |\n");
	for (int i = 0; i < quantidade_zonas; i++)
	{
		printf("     %d          ", (i+1));
		printf("%d", habitabilidade[i]);
		if (habitabilidade[i]<=40)
		{
			printf("            Inadequada \n");
			num_categorias[0]++;
		} 
		else	if (habitabilidade[i] <=60)
		{
			printf("            Aceitável \n");
			num_categorias[1]++;
		} 
		else if (habitabilidade[i] <=80)
		{
			printf("            Favorável \n");
			num_categorias[2]++;
		} 
		else if (habitabilidade[i]<=100)
		{
			printf("            Excelente \n");
			num_categorias[3]++;
		} 
	}
	printf("\nZonas Inadequadas: %d \n", num_categorias[0]);
	printf("Zonas Aceitáveis: %d \n", num_categorias[1]);
	printf("Zonas Favoráveis: %d \n", num_categorias[2]);
	printf("Zonas Excelentes: %d \n", num_categorias[3]);
	
	printf("Defina a pontuação total de habitabilidade que pretende atingir: \n");
	scanf("%d", &objetivo);
	
	return 0;
}