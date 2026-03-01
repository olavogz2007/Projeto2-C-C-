#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<conio2.h>
#include<windows.h>

/* INTEGRANTES
João Guilherme da Silva Rocha
Leandro Pavanelli Liveranski
Olavo Gomes de Souza
Pedro Henrique Cabrini de Araujo 
*/


struct TpCliente{
	char Nome[30],CPF[15],Telefone[11];
	int Status;
};

struct TpCarro{
	char Modelo[15],Categoria[15];
	int Cod,Status;
	float Preco;
};

struct TpLocacao{
	char CPF[15];
	int CodCar, Status,Qtde;
	float Preco;
};

//Declaração de FUNÇÕES
void Moldura(int CI, int LI, int CF, int LF, int CorT, int CorF);
char MenuPrincipal(void);
void CriarArquivos(void);
char MenuCadastro(void);
void Cadastros(void);
int BuscaBinariaCliente(FILE *Ptr,char CPF[15]);
void InsertionSortCliente(FILE *Ptr);
void CadastrarCliente(void);

void CriarArquivos(void)
{
	FILE *Ptr;
	Ptr = fopen("Clientes.dat","ab");
	fclose(Ptr);
	
	Ptr = fopen("Carros.dat","ab");
	fclose(Ptr);
	
	Ptr = fopen("Locacoes.dat","ab");
	fclose(Ptr);
}

void LimpaMenu(void)
{
	gotoxy(3,6);
	printf("                             ");
	gotoxy(3,7);
	printf("                             ");
	gotoxy(3,8);
	printf("                             ");
	gotoxy(3,9);
	printf("                             ");
	gotoxy(3,10);
	printf("                             ");
	gotoxy(3,11);
	printf("                             ");
	gotoxy(3,12);
	printf("                             ");
	gotoxy(3,13);
	printf("                             ");
	gotoxy(3,14);	
	printf("                             ");
	gotoxy(3,15);
	printf("                             ");
	gotoxy(3,16);
	printf("                             ");
	gotoxy(3,17);
	printf("                             ");
	gotoxy(3,18);
	printf("                             ");
	gotoxy(3,19);  
	printf("                             ");
	gotoxy(3,20);
	printf("                             ");
}

void LimpaTela(void)
{
	gotoxy(35,6);
	printf("                                                ");
	gotoxy(35,7);
	printf("                                                ");
	gotoxy(35,8);
	printf("                                                ");
	gotoxy(35,9);
	printf("                                                ");
	gotoxy(35,10);
	printf("                                                ");
	gotoxy(35,11);
	printf("                                                ");
	gotoxy(35,12);
	printf("                                                ");
	gotoxy(35,13);
	printf("                                                ");
	gotoxy(35,14);
	printf("                                                ");
	gotoxy(35,15);
	printf("                                                ");
	gotoxy(35,16);
	printf("                                                ");
	gotoxy(35,17);
	printf("                                                ");
	gotoxy(35,18);
	printf("                                                ");
	gotoxy(35,19);
	printf("                                                ");
	gotoxy(35,20);
	printf("                                                ");
	gotoxy(13,23);
	printf("                                                                ");
}

void Moldura(int CI, int LI, int CF, int LF, int CorT, int CorF)
{
	int i;
	textcolor(CorT);
	textbackground(CorF);
	gotoxy(CI,LI);
	printf("%c",201);
	gotoxy(CF,LI);
	printf("%c",187);
	gotoxy(CI,LF);
	printf("%c",200);
	gotoxy(CF,LF);
	printf("%c",188);
	
	for(i=CI+1; i<CF; i++)
	{
		gotoxy(i,LI);
		printf("%c",205);
		gotoxy(i,LF);
		printf("%c",205);
	}
	
	for(i=LF-1; i>LI; i--)
	{
		gotoxy(CF,i);
		printf("%c",186);
		gotoxy(CI,i);
		printf("%c",186);
	}
	textcolor(7);
	textbackground(0);
}

char MenuPrincipal(void)
{
	LimpaMenu();
	LimpaTela();
	Moldura(1,1,84,25,8,0);
	Moldura(2,2,83,4,8,0);
	gotoxy(25,3);
	printf("### SISTEMA DE LOCACAO DE VEICULOS ###");
	Moldura(34,5,83,21,8,0);
	Moldura(2,22,83,24,8,0);
	gotoxy(3,23);
	printf("Mensagem: ");
	Moldura(2,5,33,21,9,0);
	gotoxy(7,6);
	printf("### MENU PRINCIPAL ###");
	gotoxy(4,8);
	printf("[A] CADASTROS");
	gotoxy(4,9);
	printf("[B] EXCLUSOES");
	gotoxy(4,10);
	printf("[C] ALTERACOES");
	gotoxy(4,11);
	printf("[D] LISTAGENS");
	gotoxy(4,12);
	printf("[E] RELATORIOS");
	gotoxy(4,13);
	printf("[ESC] FINALIZAR");
	gotoxy(4,15);
	textcolor(4);
	printf("Opcao: ");
	textcolor(7);
	return toupper(getche());
}

char MenuCadastro(void)
{
	Moldura(1,1,84,25,8,0);
	Moldura(2,2,83,4,8,0);
	gotoxy(25,3);
	printf("### SISTEMA DE LOCACAO DE VEICULOS ###");
	Moldura(34,5,83,21,8,0);
	Moldura(2,22,83,24,8,0);
	gotoxy(3,23);
	printf("Mensagem: ");
	Moldura(2,5,33,21,9,0);
	gotoxy(7,6);
	printf("### MENU CADASTROS ###");
	gotoxy(4,8);
	printf("[A] CADASTRAR CLIENTES");
	gotoxy(4,9);
	printf("[B] CADASTRAR CARROS");
	gotoxy(4,10);
	printf("[C] CADASTRAR LOCACOES");
	gotoxy(4,11);
	printf("[ESC] VOLTAR");
	gotoxy(4,13);
	textcolor(4);
	printf("Opcao: ");
	textcolor(7);
	return toupper(getche());
}

char MenuExclusao(void)
{
	Moldura(1,1,84,25,8,0);
	Moldura(2,2,83,4,8,0);
	gotoxy(25,3);
	printf("### SISTEMA DE LOCACAO DE VEICULOS ###");
	Moldura(34,5,83,21,8,0);
	Moldura(2,22,83,24,8,0);
	gotoxy(3,23);
	printf("Mensagem: ");
	Moldura(2,5,33,21,9,0);
	gotoxy(7,6);
	printf("### MENU EXCLUSAO ###");
	gotoxy(4,8);
	printf("[A] EXCLUIR CLIENTES");
	gotoxy(4,9);
	printf("[B] EXCLUIR CARROS");
	gotoxy(4,10);
	printf("[C] EXCLUIR LOCACOES");
	gotoxy(4,11);
	printf("[ESC] VOLTAR");
	gotoxy(4,13);
	textcolor(4);
	printf("Opcao: ");
	textcolor(7);
	return toupper(getche());
}

char MenuAlteracao(void)
{
	Moldura(1,1,84,25,8,0);
	Moldura(2,2,83,4,8,0);
	gotoxy(25,3);
	printf("### SISTEMA DE LOCACAO DE VEICULOS ###");
	Moldura(34,5,83,21,8,0);
	Moldura(2,22,83,24,8,0);
	gotoxy(3,23);
	printf("Mensagem: ");
	Moldura(2,5,33,21,9,0);
	gotoxy(7,6);
	printf("### MENU ALTERACAO ###");
	gotoxy(4,8);
	printf("[A] ALTERAR CLIENTES");
	gotoxy(4,9);
	printf("[B] ALTERAR CARROS");
	gotoxy(4,10);
	printf("[C] ALTERAR LOCACOES");
	gotoxy(4,11);
	printf("[ESC] VOLTAR");
	gotoxy(4,13);
	textcolor(4);
	printf("Opcao: ");
	textcolor(7);
	return toupper(getche());
}

char MenuListagens(void)
{
	Moldura(1,1,84,25,8,0);
	Moldura(2,2,83,4,8,0);
	gotoxy(25,3);
	printf("### SISTEMA DE LOCACAO DE VEICULOS ###");
	Moldura(34,5,83,21,8,0);
	Moldura(2,22,83,24,8,0);
	gotoxy(3,23);
	printf("Mensagem: ");
	Moldura(2,5,33,21,9,0);
	gotoxy(7,6);
	printf("### MENU LISTAGENS ###");
	gotoxy(4,8);
	printf("[A] LISTAR CLIENTES");
	gotoxy(4,9);
	printf("[B] LISTAR CARROS POR MODELO");
	gotoxy(4,10);
	printf("[C] LISTAR CARROS POR CODIGO");
	gotoxy(4,11);
	printf("[D] LISTAR LOCACOES");
	gotoxy(4,12);
	printf("[ESC] VOLTAR");
	gotoxy(4,14);
	textcolor(4);
	printf("Opcao: ");
	textcolor(7);
	return toupper(getche());
}

char MenuRelatorios(void)
{
	Moldura(1,1,84,25,8,0);
	Moldura(2,2,83,4,8,0);
	gotoxy(25,3);
	printf("### SISTEMA DE LOCACAO DE VEICULOS ###");
	Moldura(34,5,83,21,8,0);
	Moldura(2,22,83,24,8,0);
	gotoxy(3,23);
	printf("Mensagem: ");
	Moldura(2,5,33,21,9,0);
	gotoxy(7,6);
	printf("### MENU RELATORIOS ###");
	gotoxy(4,8);
	printf("[A] CLIENTES COM + 3 LOCACOES");
	gotoxy(4,9);
	printf("[B] CARROS PELA CATEGORIA ");
	gotoxy(4,10);
	printf("[C] MAIOR QUE O LIMITE");
	gotoxy(4,11);
	printf("[D] RELATORIO COMPLETO");
	gotoxy(4,12);
	printf("[ESC] VOLTAR");
	gotoxy(4,14);
	textcolor(4);
	printf("Opcao: ");
	textcolor(7);
	return toupper(getche());
}

int BuscaBinariaCliente(FILE *Ptr,char CPF[15])
{
	TpCliente A;
	int i,f,m,a,b,TL;
	fseek(Ptr,0,2);//Colocar ponteiro no Final
	i=0;
	f = (ftell(Ptr)-sizeof(TpCliente)) / sizeof(TpCliente);// f = TL-1
	m = f/2;
	fseek(Ptr,m*sizeof(TpCliente),0);
	fread(&A,sizeof(TpCliente),1,Ptr);
	while(i<f && (strcmp(A.CPF,CPF)!=0 || A.Status != 1)) 
	{
		if(strcmp(A.CPF,CPF)<0)
			i = m+1;
		else
			f = m;
		m = (i+f)/2;
		fseek(Ptr,m*sizeof(TpCliente),0);
		fread(&A,sizeof(TpCliente),1,Ptr);
	}
	if(strcmp(A.CPF,CPF)==0 && A.Status == 1)
		return ftell(Ptr) - sizeof(TpCliente);
	else
	if(strcmp(A.CPF,CPF)==0 && A.Status != 1)
	{
		a=m;
		fseek(Ptr,sizeof(TpCliente),0);
		fread(&A,sizeof(TpCliente),1,Ptr);
		while(a>0 && (strcmp(A.CPF,CPF)!=0 || A.Status != 1))
		{
			a--;
			fseek(Ptr,a*sizeof(TpCliente),0);
			fread(&A,sizeof(TpCliente),1,Ptr);
		}
		b=m;
		fseek(Ptr,sizeof(TpCliente),0);
		fread(&A,sizeof(TpCliente),1,Ptr);
		while(b<TL && (strcmp(A.CPF,CPF)!=0 || A.Status != 1))
		{
			b++;
			fseek(Ptr,b*sizeof(TpCliente),0);
			fread(&A,sizeof(TpCliente),1,Ptr);
		}
		fseek(Ptr,a*sizeof(TpCliente),0);
		fread(&A,sizeof(TpCliente),1,Ptr);
		if(strcmp(A.CPF,CPF)==0 && A.Status == 1)
			return ftell(Ptr) - sizeof(TpCliente);
		fseek(Ptr,b*sizeof(TpCliente),0);
		fread(&A,sizeof(TpCliente),1,Ptr);
		if(strcmp(A.CPF,CPF)==0 && A.Status == 1)
			return ftell(Ptr) -sizeof(TpCliente);
		else
			return -1;
	}
	else
		return -1;
}

int BuscaSequencialCliente(FILE *Ptr,char CPF[15])
{
	TpCliente A;
	int a;
	rewind(Ptr);
	fread(&A,sizeof(TpCliente),1,Ptr);
	while(!feof(Ptr) && (strcmp(A.CPF,CPF)<0 || A.Status != 1))
		fread(&A,sizeof(TpCliente),1,Ptr);
	if(!feof(Ptr) && strcmp(A.CPF,CPF)==0)
		return ftell(Ptr) - sizeof(TpCliente);
	else
		return -1;
}

void InsertionSortCliente(FILE *Ptr)
{
	TpCliente A,B;
	int a;
	fseek(Ptr,0,2);//Colocar ponteiro no Final
	a = (ftell(Ptr) - sizeof(TpCliente))/sizeof(TpCliente); // a = TL-1
	fseek(Ptr,a*sizeof(TpCliente),0);
	fread(&A,sizeof(TpCliente),1,Ptr);
	fseek(Ptr,(a-1)*sizeof(TpCliente),0);
	fread(&B,sizeof(TpCliente),1,Ptr);
	while(a > 0 && strcmp(A.CPF,B.CPF)< 0)
	{
		fseek(Ptr,a*sizeof(TpCliente),0);
		fwrite(&B,sizeof(TpCliente),1,Ptr);
		fseek(Ptr,(a-1)*sizeof(TpCliente),0);
		fwrite(&A,sizeof(TpCliente),1,Ptr);
		a--;
		fseek(Ptr,a*sizeof(TpCliente),0);
		fread(&A,sizeof(TpCliente),1,Ptr);
		fseek(Ptr,(a-1)*sizeof(TpCliente),0);
		fread(&B,sizeof(TpCliente),1,Ptr);
	}
}

int BuscaBinariaCarro(FILE *Ptr, int cod)
{
	TpCarro A;
	int i,f,m,a,b,TL;
	i=0;
	fseek(Ptr,0,2);
	f = (ftell(Ptr)-sizeof(TpCarro)) / sizeof(TpCarro);
	m = f/2;
	fseek(Ptr,m*sizeof(TpCarro),0);
	fread(&A,sizeof(TpCarro),1,Ptr);
	while(i<f && (A.Cod != cod || A.Status != 1)) 
	{
		if(A.Cod < cod)
			i = m+1;
		else
			f = m;
		m = (i+f) / 2;
		fseek(Ptr,m*sizeof(TpCarro),0);
		fread(&A,sizeof(TpCarro),1,Ptr);
	}
	if(A.Cod == cod && A.Status == 1)
		return ftell(Ptr) - sizeof(TpCarro);
	else
	if(A.Cod == cod && A.Status != 1)
	{
		a=m;
		fseek(Ptr,a*sizeof(TpCarro),0);
		fread(&A,sizeof(TpCarro),1,Ptr);
		while(a> 0 && (A.Cod != cod || A.Status != 1))
		{
			a--;
			fseek(Ptr,a*sizeof(TpCarro),0);
			fread(&A,sizeof(TpCarro),1,Ptr);
		}
		b=m;
		fseek(Ptr,b*sizeof(TpCarro),0);
		fread(&A,sizeof(TpCarro),1,Ptr);
		while(b < TL && (A.Cod != cod || A.Status != 1))
		{
			b++;
			fseek(Ptr,b*sizeof(TpCarro),0);
			fread(&A,sizeof(TpCarro),1,Ptr);
		}
		fseek(Ptr,a*sizeof(TpCarro),0);
		fread(&A,sizeof(TpCarro),1,Ptr);
		if(A.Cod == cod && A.Status == 1)
			return ftell(Ptr) - sizeof(TpCarro);
		fseek(Ptr,b*sizeof(TpCarro),0);
		fread(&A,sizeof(TpCarro),1,Ptr);
		if(A.Cod == cod && A.Status == 1)
			return ftell(Ptr) - sizeof(TpCarro);
		else
			return -1;
	}
	else
		return -1;
}

void InsertionSortCarro(FILE *Ptr)
{
	TpCarro A,B;
	int a;
	fseek(Ptr,0,2);
	a = (ftell(Ptr)-sizeof(TpCarro)) / sizeof(TpCarro);
	fseek(Ptr,a*sizeof(TpCarro),0);
	fread(&A,sizeof(TpCarro),1,Ptr);
	fseek(Ptr,(a-1)*sizeof(TpCarro),0);
	fread(&B,sizeof(TpCarro),1,Ptr);
	while(a > 0 && B.Cod > A.Cod)
	{
		fseek(Ptr,a*sizeof(TpCarro),0);
		fwrite(&B,sizeof(TpCarro),1,Ptr);
		fseek(Ptr,(a-1)*sizeof(TpCarro),0);
		fwrite(&A,sizeof(TpCarro),1,Ptr);
		a--;
		fseek(Ptr,a*sizeof(TpCarro),0);
		fread(&A,sizeof(TpCarro),1,Ptr);
		fseek(Ptr,(a-1)*sizeof(TpCarro),0);
		fread(&B,sizeof(TpCarro),1,Ptr);
	}
}

int BuscaExaustivaLocacao(FILE *Ptr,char CPF[15],int cod)
{
	TpLocacao A;
	rewind(Ptr);
	fread(&A,sizeof(TpLocacao),1,Ptr);
	while(!feof(Ptr) && (strcmp(A.CPF,CPF) !=0 || A.CodCar != cod || A.Status != 1))
		fread(&A,sizeof(TpLocacao),1,Ptr);
	if(!feof(Ptr))
		return ftell(Ptr) - sizeof(TpLocacao);
	else
		return -1;
}


int BuscaSentinelaLocacaoCli(FILE *Ptr,char CPF[15])
{
	TpLocacao A;
	int sent,pos;
	
	fseek(Ptr,0,2); 
	sent = ftell(Ptr) / sizeof(TpLocacao);// POSIÇÃO DO SENTINELA
	strcpy(A.CPF,CPF);
	A.Status = 1;
	fwrite(&A,sizeof(TpLocacao),1,Ptr);//INSERE O SENTINELA
	
	rewind(Ptr); 
	fread(&A,sizeof(TpLocacao),1,Ptr);
	while(strcmp(A.CPF,CPF)!=0 || A.Status != 1) 
		fread(&A,sizeof(TpLocacao),1,Ptr);
	pos = (ftell(Ptr) - sizeof(TpLocacao)) / sizeof(TpLocacao); //POSIÇÃO DO PONTEIRO
	
	fseek(Ptr,sent*sizeof(TpLocacao),0);
	fread(&A,sizeof(TpLocacao),1,Ptr);
	A.Status = 0;// AQUI DESABILITA O SENTINELA(INATIVA O SENTINELA)
	fseek(Ptr,sent*sizeof(TpLocacao),0);
	fwrite(&A,sizeof(TpLocacao),1,Ptr);

	if(pos != sent) // achou
		return pos * sizeof(TpLocacao);
	else // nao achou
		return -1;
}

int BuscaSentinelaLocacaoCar(FILE *Ptr,int cod)
{
	TpLocacao A;
	int sent,pos;
	
	fseek(Ptr,0,2);
	sent = ftell(Ptr) / sizeof(TpLocacao);//POSIÇÃO DO SENTINELA
	A.CodCar = cod;
	A.Status = 1;
	fwrite(&A,sizeof(TpLocacao),1,Ptr);// INSERE OS DADOS DO SENTINELA
	
	rewind(Ptr);
	fread(&A,sizeof(TpLocacao),1,Ptr);
	while(A.CodCar != cod || A.Status != 1)
		fread(&A,sizeof(TpLocacao),1,Ptr);
	pos = (ftell(Ptr) - sizeof(TpLocacao)) / sizeof(TpLocacao);//POSIÇÃO DO PONTEIRO
	
	fseek(Ptr,sent*sizeof(TpLocacao),0);
	fread(&A,sizeof(TpLocacao),1,Ptr);
	A.Status = 0;// AQUI DESABILITA O SENTINELA(INATIVA O SENTINELA)
	fseek(Ptr,sent*sizeof(TpLocacao),0);
	fwrite(&A,sizeof(TpLocacao),1,Ptr);
	
	if(pos != sent)//ACHOU
		return pos * sizeof(TpLocacao);
	else// NÃO ACHOU
		return -1;
}

void BubbleSortCarro(FILE *Ptr)
{
	TpCarro A,B;
	int a,b;
	fseek(Ptr,0,2);
	a = ftell(Ptr) / sizeof(TpCarro);// a = TL
	while(a>0)
	{
		for(b=0;b<a-1;b++)
		{
			fseek(Ptr,b*sizeof(TpCarro),0);
			fread(&A,sizeof(TpCarro),1,Ptr);
			fseek(Ptr,(b+1)*sizeof(TpCarro),0);
			fread(&B,sizeof(TpCarro),1,Ptr);
			if(strcmp(A.Modelo,B.Modelo)>0)
			{
				fseek(Ptr,b*sizeof(TpCarro),0);
				fwrite(&B,sizeof(TpCarro),1,Ptr);
				fseek(Ptr,(b+1)*sizeof(TpCarro),0);
				fwrite(&A,sizeof(TpCarro),1,Ptr);
			}
		}
		a--;
	}
}

void SelectionSortCarro(FILE *Ptr)
{
	TpCarro M,A;
	int TL,pos,i;
	fseek(Ptr,0,2);
	TL = ftell(Ptr) / sizeof(TpCarro);
	while(TL > 0)
	{
		pos = 0;
		fseek(Ptr,pos*sizeof(TpCarro),0);
		fread(&M,sizeof(TpCarro),1,Ptr);
		for(i=1;i<TL;i++)
		{
			fseek(Ptr,i*sizeof(TpCarro),0);
			fread(&A,sizeof(TpCarro),1,Ptr);
			if(A.Cod > M.Cod)
			{
				pos = i;
				fseek(Ptr,pos*sizeof(TpCarro),0);
				fread(&M,sizeof(TpCarro),1,Ptr);
			}
		}
		if(pos < TL-1)
		{
			fseek(Ptr,pos*sizeof(TpCarro),0);
			fwrite(&A,sizeof(TpCarro),1,Ptr);
			fseek(Ptr,(TL-1)*sizeof(TpCarro),0);
			fwrite(&M,sizeof(TpCarro),1,Ptr);
		}
		TL--;
	}
}

//void BubbleSortCliente(FILE *Ptr)
//{
//	TpCliente A,B;
//	int a,b;
//	fseek(Ptr,0,2);
//	a = ftell(Ptr) / sizeof(TpCliente);// TL
//	while(a > 0)
//	{
//		for(b=0;b<a-1;b++)
//		{
//			fseek(Ptr,b*sizeof(TpCliente),0);
//			fread(&A,sizeof(TpCliente),1,Ptr);
//			fseek(Ptr,(b+1)*sizeof(TpCliente),0);
//			fread(&B,sizeof(TpCliente),1,Ptr);
//			if(strcmp(A.CPF,B.CPF)>0)
//			{
//				fseek(Ptr,b*sizeof(TpCliente),0);
//				fwrite(&B,sizeof(TpCliente),1,Ptr);
//				fseek(Ptr,(b+1)*sizeof(TpCliente),0);
//				fwrite(&A,sizeof(TpCliente),1,Ptr);
//			}
//		}
//		a--;
//	}
//}

//void SelectionSortCliente(FILE *Ptr)
//{
//	TpCliente A,M;
//	int TL,pos,a;
//	fseek(Ptr,0,2);
//	TL = ftell(Ptr) / sizeof(TpCliente);
//	while(TL > 0)
//	{
//		pos = 0;
//		fseek(Ptr,pos*sizeof(TpCliente),0);
//		fread(&M,sizeof(TpCliente),1,Ptr);
//		for(a=0;a<TL;a++)
//		{
//			fseek(Ptr,a*sizeof(TpCliente),0);
//			fread(&A,sizeof(TpCliente),1,Ptr);
//			if(strcmp(A.CPF,M.CPF)>0)
//			{
//				pos = a;
//				fseek(Ptr,pos*sizeof(TpCliente),0);
//				fread(&M,sizeof(TpCliente),1,Ptr);
//			}
//		}
//		if(pos < TL-1)
//		{
//			fseek(Ptr,pos*sizeof(TpCliente),0);
//			fwrite(&A,sizeof(TpCliente),1,Ptr);
//			fseek(Ptr,a*sizeof(TpCliente),0);
//			fwrite(&M,sizeof(TpCliente),1,Ptr);
//		}
//		TL--;
//	}
//}

void CadastrarCliente(void)
{
	TpCliente A;
	FILE *Ptr = fopen("Clientes.dat","rb+");
	int pos;
	LimpaTela();
	gotoxy(45,6);
	printf("### CADASTRAR CLIENTES ###");
	gotoxy(35,7);
	printf("CPF do Cliente: ");
	fflush(stdin);
	gets(A.CPF);
	while(strcmp(A.CPF,"\0")!=0)
	{
		pos = BuscaBinariaCliente(Ptr,A.CPF);
		if(pos != -1)
		{
			gotoxy(13,23);
			printf("Cliente ja Cadastrado!");
		}
		else
		{
			gotoxy(35,8);
			printf("Nome: ");
			fflush(stdin);
			gets(A.Nome);
			gotoxy(35,9);
			printf("Telefone: ");
			fflush(stdin);
			gets(A.Telefone);
			A.Status = 1;
			fseek(Ptr,0,2);//posiciona o ponteiro no FINAL, para poder cadastrar o cliente no final do arquivo
			fwrite(&A,sizeof(TpCliente),1,Ptr);
			InsertionSortCliente(Ptr);
			gotoxy(13,23);
			printf("Cliente Cadastrado com Sucesso!");
		}
		getch();
		LimpaTela();
		gotoxy(45,6);
		printf("### CADASTRAR CLIENTES ###");
		gotoxy(35,7);
		printf("CPF do Cliente: ");
		fflush(stdin);
		gets(A.CPF);
	}
	fclose(Ptr);
}

void CadastrarCarro(void)
{
	TpCarro A;
	FILE *Ptr = fopen("Carros.dat","rb+");
	int pos;
	LimpaTela();
	gotoxy(46,6);
	printf("### CADASTRAR CARROS ###");
	gotoxy(35,7);
	printf("Codigo do Carro: ");
	scanf("%d",&A.Cod);
	while(A.Cod > 0)
	{
		pos = BuscaBinariaCarro(Ptr, A.Cod);
		if(pos != -1)
		{
			gotoxy(13,23);
			printf("Carro ja Cadastrado!");
		}
		else
		{
			gotoxy(35,8);
			printf("Categoria: ");
			fflush(stdin);
			gets(A.Categoria);
			gotoxy(35,9);
			printf("Modelo: ");
			fflush(stdin);
			gets(A.Modelo);
			gotoxy(35,10);
			printf("Preco: ");
			scanf("%f",&A.Preco);
			A.Status = 1;
			fseek(Ptr,0,2);
			fwrite(&A,sizeof(TpCarro),1,Ptr);
			InsertionSortCarro(Ptr);
			gotoxy(13,23);
			printf("Carro Cadastrado com Sucesso!");
		}
		getch();
		LimpaTela();
		gotoxy(46,6);
		printf("### CADASTRAR CARROS ###");
		gotoxy(35,7);
		printf("Codigo do Carro: ");
		scanf("%d",&A.Cod);
	}
	fclose(Ptr);
}

void CadastrarLocacao(void)
{
	TpLocacao L;
	TpCarro C;
	FILE *PtrLoca = fopen("Locacoes.dat","rb+");
	FILE *PtrCli = fopen("Clientes.dat","rb");
	FILE *PtrCar = fopen("Carros.dat","rb");
	int pos,num;
	LimpaTela();
	gotoxy(46,6);
	printf("### CADASTRAR LOCACAO ###");
	gotoxy(35,7);
	printf("CPF do Cliente: ");
	fflush(stdin);
	gets(L.CPF);
	while(strcmp(L.CPF,"\0")!=0)
	{
		pos = BuscaBinariaCliente(PtrCli,L.CPF);
		if(pos == -1)
		{
			gotoxy(13,23);
			printf("Cliente nao Cadastrado!");
		}
		else
		{
			gotoxy(35,8);
			printf("Codigo do Carro: ");
			scanf("%d",&L.CodCar);
			num = BuscaBinariaCarro(PtrCar,L.CodCar);
			if(num == -1)
			{
				gotoxy(13,23);
				printf("Carro nao Cadastrado!");
			}
			else
			{
				pos = BuscaExaustivaLocacao(PtrLoca,L.CPF,L.CodCar);
				if(pos != -1)
				{
					gotoxy(13,23);
					printf("Locacao ja Cadastrada!");
				}
				else
				{
					gotoxy(35,9);
					printf("Quantidade de Dias: ");
					scanf("%d",&L.Qtde);
					fseek(PtrCar,num,0);
					fread(&C,sizeof(TpCarro),1,PtrCar);
					L.Preco = L.Qtde * C.Preco;
					L.Status = 1;
					fseek(PtrLoca,0,2);
					fwrite(&L,sizeof(TpLocacao),1,PtrLoca);
					gotoxy(13,23);
					printf("Locacao Cadastrada com Sucesso!");
				}
			}
		}
		getch();
		LimpaTela();
		gotoxy(46,6);
		printf("### CADASTRAR LOCACAO ###");
		gotoxy(35,7);
		printf("CPF do Cliente: ");
		fflush(stdin);
		gets(L.CPF);
	}
	fclose(PtrLoca);
	fclose(PtrCli);
	fclose(PtrCar);
}

void ExcluirCliente(void)
{
	TpCliente A;
	TpLocacao L;
	FILE *PtrCli = fopen("Clientes.dat","rb+");
	FILE *PtrLoca = fopen("Locacoes.dat","rb+");
	int pos,num,a,TL,posLoc;
	LimpaTela();
	gotoxy(46,6);
	printf("### EXCLUIR CLIENTES ###");
	gotoxy(35,7);
	printf("CPF a Excluir: ");
	fflush(stdin);
	gets(A.CPF);
	while(strcmp(A.CPF,"\0")!=0)
	{
		pos = BuscaBinariaCliente(PtrCli,A.CPF);
		if(pos == -1)
		{
			gotoxy(13,23);
			printf("Cliente nao Cadastrado!");
		}
		else
		{
			fseek(PtrCli,pos,0);
			fread(&A,sizeof(TpCliente),1,PtrCli);
			gotoxy(35,8);
			printf("CPF: %s",A.CPF);
			gotoxy(35,9);
			printf("Nome: %s",A.Nome);
			gotoxy(35,10);
			printf("Telefone: %s",A.Telefone);
			gotoxy(35,11);
			printf("Deseja mesmo Excluir (S/N)? ");
			if(toupper(getche()) == 'S')
			{
				A.Status = 0;
				fseek(PtrCli,pos,0);
				fwrite(&A,sizeof(TpCliente),1,PtrCli);
				//EXCLUI DO ARQUIVO LOCAÇÃO
				fseek(PtrLoca,0,2);
				TL = ftell(PtrLoca) / sizeof(TpLocacao);		
				a = 0;
				while(a < TL)
				{
					num = BuscaSentinelaLocacaoCli(PtrLoca,A.CPF);
					if(num != -1) // achou o CPF cliente
					{
						fseek(PtrLoca,num,0);
						fread(&L,sizeof(TpLocacao),1,PtrLoca);
						L.Status = 0;
						fseek(PtrLoca,num,0);
						fwrite(&L,sizeof(TpLocacao),1,PtrLoca);
					}
					a++;
				}		
				gotoxy(13,23);
				printf("Exclusao Bem Sucedida!");
			}
			else
			{
				gotoxy(13,23);
				printf("Exclusao Cancelada!");
			}
		}
		getch();
		LimpaTela();
		gotoxy(46,6);
		printf("### EXCLUIR CLIENTES ###");
		gotoxy(35,7);
		printf("CPF a Excluir: ");
		fflush(stdin);
		gets(A.CPF);
	}
	fclose(PtrCli);
	fclose(PtrLoca);
}

void ExcluirCarro(void)
{
	TpCarro A;
	TpLocacao L;
	FILE *PtrCar = fopen("Carros.dat","rb+");
	FILE *PtrLoca = fopen("Locacoes.dat","rb+");
	int pos,TL,a,num;
	LimpaTela();
	gotoxy(47,6);
	printf("### EXCLUIR CARROS ###");
	gotoxy(35,7);
	printf("Codigo a excluir: ");
	scanf("%d",&A.Cod);
	while(A.Cod > 0)
	{
		pos = BuscaBinariaCarro(PtrCar,A.Cod);
		if(pos == -1)
		{
			gotoxy(13,23);
			printf("Carro nao Cadastrado!");
		}
		else
		{
			fseek(PtrCar,pos,0);
			fread(&A,sizeof(TpCarro),1,PtrCar);
			gotoxy(35,8);
			printf("Codigo: %d",A.Cod);
			gotoxy(35,9);
			printf("Categoria: %s",A.Categoria);
			gotoxy(35,10);
			printf("Modelo: %s",A.Modelo);
			gotoxy(35,11);
			printf("Preco Diaria: %.2f",A.Preco);
			gotoxy(35,12);
			printf("Confirma Exclusao (S/N)? ");
			if(toupper(getche()) == 'S')
			{
				A.Status = 0;
				fseek(PtrCar,pos,0);
				fwrite(&A,sizeof(TpCarro),1,PtrCar);
				//EXCLUI DO ARQUIVO LOCAÇÃO
				fseek(PtrLoca,0,2);
				TL = ftell(PtrLoca) / sizeof(TpLocacao);
				a=0;
				while(a < TL)
				{
					num = BuscaSentinelaLocacaoCar(PtrLoca,A.Cod);
					if(num != -1)
					{
						fseek(PtrLoca,num,0);
						fread(&L,sizeof(TpLocacao),1,PtrLoca);
						L.Status = 0;
						fseek(PtrLoca,num,0);
						fwrite(&L,sizeof(TpLocacao),1,PtrLoca);
					}
					a++;
				}
				gotoxy(13,23);
				printf("Exclusao Bem Sucedida!");
			}
			else
			{
				gotoxy(13,23);
				printf("Exclusao Cancelada!");
			}
		}
		getch();
		LimpaTela();
		gotoxy(47,6);
		printf("### EXCLUIR CARROS ###");
		gotoxy(35,7);
		printf("Codigo a excluir: ");
		scanf("%d",&A.Cod);
	}
	fclose(PtrCar);
	fclose(PtrLoca);
}

void ExcluirLocacao(void)
{
	TpLocacao A;
	FILE *Ptr = fopen("Locacoes.dat","rb+");
	FILE *PtrCli = fopen("Clientes.dat","rb");
	FILE *PtrCar = fopen("Carros.dat","rb");
	int pos,num;
	LimpaTela();
	gotoxy(47,6);
	printf("### EXCLUIR LOCACAO ###");
	gotoxy(35,7);
	printf("CPF do Cliente: ");
	fflush(stdin);
	gets(A.CPF);
	while(strcmp(A.CPF,"\0")!=0)
	{
		pos = BuscaBinariaCliente(PtrCli,A.CPF);
		if(pos == -1)
		{
			gotoxy(13,23);
			printf("Cliente nao Cadastrado!");
		}
		else
		{
			gotoxy(35,8);
			printf("Codigo do Carro: ");
			scanf("%d",&A.CodCar);
			num = BuscaBinariaCarro(PtrCar,A.CodCar);
			if(num == -1)
			{
				gotoxy(13,23);
				printf("Carro nao Cadastrado!");
			}
			else
			{
				pos = BuscaExaustivaLocacao(Ptr,A.CPF,A.CodCar);
				if(pos == -1)
				{
					gotoxy(13,23);
					printf("Locacao nao Cadastrada!");
				}
				else
				{
					fseek(Ptr,pos,0);
					fread(&A,sizeof(TpLocacao),1,Ptr);
					gotoxy(35,9);
					printf("CPF Cliente: %s",A.CPF);
					gotoxy(35,10);
					printf("Codigo Carro: %d",A.CodCar);
					gotoxy(35,11);
					printf("Quantidade de dias: %d",A.Qtde);
					gotoxy(35,12);
					printf("Preco Final: %.2f",A.Preco);
					gotoxy(35,13);
					printf("Confirma Exclusao (S/N)? ");
					if(toupper(getche()) == 'S')
					{
						A.Status = 0;
						fseek(Ptr,pos,0);
						fwrite(&A,sizeof(TpLocacao),1,Ptr);
						gotoxy(13,23);
						printf("Exclusao Bem Sucedida!");
					}
					else
					{
						gotoxy(13,23);
						printf("Exclusao Cancelada!");	
					}
				}
				
			}
		}
		getch();
		LimpaTela();
		gotoxy(47,6);
		printf("### EXCLUIR LOCACAO ###");
		gotoxy(35,7);
		printf("CPF do Cliente: ");
		fflush(stdin);
		gets(A.CPF);
	}
	fclose(Ptr);
	fclose(PtrCli);
	fclose(PtrCar);
}

void AlterarCliente(void)
{
	TpCliente A;
	FILE *Ptr = fopen("Clientes.dat","rb+");
	int pos;
	LimpaTela();
	gotoxy(47,6);
	printf("### ALTERAR CLIENTES ###");
	gotoxy(35,7);
	printf("CPF a Alterar: ");
	fflush(stdin);
	gets(A.CPF);
	while(strcmp(A.CPF,"\0")!=0)
	{
		pos = BuscaSequencialCliente(Ptr,A.CPF);
		if(pos == -1)
		{
			gotoxy(13,23);
			printf("Cliente nao Cadastrado!");
		}
		else
		{
			fseek(Ptr,pos,0);
			fread(&A,sizeof(TpCliente),1,Ptr);
			gotoxy(35,8);
			printf("CPF: %s",A.CPF);
			gotoxy(35,9);
			printf("Nome: %s",A.Nome);
			gotoxy(35,10);
			printf("Telefone: %s",A.Telefone);
			gotoxy(35,11);
			printf("Deseja mesmo Alterar (S/N)? ");
			if(toupper(getche()) == 'S')
			{
				gotoxy(35,12);
				printf("Novo Nome: ");
				fflush(stdin);
				gets(A.Nome);
				gotoxy(35,13);
				printf("Novo Telefone: ");
				fflush(stdin);
				gets(A.Telefone);				
				fseek(Ptr,pos,0);
				fwrite(&A,sizeof(TpCliente),1,Ptr);
				gotoxy(13,23);
				printf("Alteracao Bem Sucedida!");
			}
			else
			{
				gotoxy(13,23);
				printf("Alteracao Cancelada!");
			}
		}
		getch();
		LimpaTela();
		gotoxy(47,6);
		printf("### ALTERAR CLIENTES ###");
		gotoxy(35,7);
		printf("CPF a Alterar: ");
		fflush(stdin);
		gets(A.CPF);
	}
	fclose(Ptr);
}

void AlterarCarro(void)
{
	TpCarro A;
	FILE *Ptr = fopen("Carros.dat","rb+");
	int pos;
	LimpaTela();
	gotoxy(46,6);
	printf("### ALTERAR CARROS ###");
	gotoxy(35,7);
	printf("Codigo a Alterar: ");
	scanf("%d",&A.Cod);
	while(A.Cod > 0)
	{
		pos = BuscaBinariaCarro(Ptr,A.Cod);
		if(pos == -1)
		{
			gotoxy(13,23);
			printf("Carro nao Cadastrado!");
		}
		else
		{
			fseek(Ptr,pos,0);
			fread(&A,sizeof(TpCarro),1,Ptr);
			gotoxy(35,8);
			printf("Codigo: %d",A.Cod);
			gotoxy(35,9);
			printf("Categoria: %s",A.Categoria);
			gotoxy(35,10);
			printf("Modelo: %s",A.Modelo);
			gotoxy(35,11);
			printf("Preco Diaria: %.2f",A.Preco);
			gotoxy(35,12);
			printf("Deseja mesmo Alterar (S/N)? ");
			if(toupper(getche())== 'S')
			{
				gotoxy(35,13);
				printf("Nova Categoria: ");
				fflush(stdin);
				gets(A.Categoria);
				gotoxy(35,14);
				printf("Novo Modelo: ");
				fflush(stdin);
				gets(A.Modelo);
				gotoxy(35,15);
				printf("Preco Diaria: ");
				scanf("%f",&A.Preco);
				fseek(Ptr,pos,0);
				fwrite(&A,sizeof(TpCarro),1,Ptr);				
				gotoxy(13,23);
				printf("Alteracao Bem Sucedida!");
			}
			else
			{
				gotoxy(13,23);
				printf("Alteracao Cancelada!");
			}
		}
		getch();
		LimpaTela();
		gotoxy(46,6);
		printf("### ALTERAR CARROS ###");
		gotoxy(35,7);
		printf("Codigo a Alterar: ");
		scanf("%d",&A.Cod);
	}
	fclose(Ptr);
}

void AlterarLocacao(void)
{
	TpLocacao A;
	TpCarro C;
	FILE *Ptr = fopen("Locacoes.dat","rb+");
	FILE *PtrCli = fopen("Clientes.dat","rb");
	FILE *PtrCar = fopen("Carros.dat","rb");
	int pos, num;
	LimpaTela();
	gotoxy(46,6);
	printf("### ALTERAR LOCACOES ###");
	gotoxy(35,7);
	printf("CPF Cliente: ");
	fflush(stdin);
	gets(A.CPF);
	while(strcmp(A.CPF,"\0")!=0)
	{
		pos = BuscaBinariaCliente(PtrCli,A.CPF);
		if(pos == -1)
		{
			gotoxy(13,23);
			printf("Cliente nao Cadastrado!");
		}
		else
		{
			gotoxy(35,8);
			printf("Codigo Carro: ");
			scanf("%d",&A.CodCar);
			num = BuscaBinariaCarro(PtrCar,A.CodCar);
			if(num == -1)
			{
				gotoxy(13,23);
				printf("Carro nao Cadastrado!");
			}
			else
			{
				pos = BuscaExaustivaLocacao(Ptr,A.CPF,A.CodCar);
				if(pos == -1)
				{
					gotoxy(13,23);
					printf("Locacao nao Cadastrada!");
				}
				else
				{
					fseek(Ptr,pos,0);
					fread(&A,sizeof(TpLocacao),1,Ptr);
					gotoxy(35,9);
					printf("CPF: %s",A.CPF);
					gotoxy(35,10);
					printf("Codigo: %d",A.CodCar);
					gotoxy(35,11);
					printf("Quantidade dias: %d",A.Qtde);
					gotoxy(35,12);
					printf("Preco Final: %.2f",A.Preco);
					gotoxy(35,13);
					printf("Deseja mesmo Alterar (S/N)? ");
					if(toupper(getche()) == 'S')
					{
						gotoxy(35,14);
						printf("Nova Quantidade dias: ");
						scanf("%d",&A.Qtde);
						fseek(PtrCar,num,0);
						fread(&C,sizeof(TpCarro),1,PtrCar);
						A.Preco = A.Qtde * C.Preco;
						fseek(Ptr,pos,0);
						fwrite(&A,sizeof(TpLocacao),1,Ptr);
						gotoxy(35,15);
						printf("Preco Final Alterado: %.2f",A.Preco);
						gotoxy(13,23);
						printf("Alteracao Bem Sucedida!");
					}
					else
					{
						gotoxy(13,23);
						printf("Alteracao Cancelada!");
					}
				}
			}
		}
		getch();
		LimpaTela();
		gotoxy(46,6);
		printf("### ALTERAR LOCACOES ###");
		gotoxy(35,7);
		printf("CPF Cliente: ");
		fflush(stdin);
		gets(A.CPF);	
	}
	fclose(Ptr);
	fclose(PtrCli);
	fclose(PtrCar);
}

void ListarCliente(void)
{
	TpCliente A;
	FILE *Ptr = fopen("Clientes.dat","rb");
	int cont,flag=0;
	LimpaTela();
	gotoxy(38,6); 
	printf("### LISTAR CLIENTES POR ORDEM DO CPF ###");
	cont=0;
	fread(&A,sizeof(TpCliente),1,Ptr);
	while(!feof(Ptr))
	{
		if(cont == 0)
		{
			if(A.Status == 1)
			{
				flag=1;
				gotoxy(35,7);
				printf("#===============================#");
				gotoxy(35,8);
				printf("CPF: %s",A.CPF);
				gotoxy(35,9);
				printf("Nome: %s",A.Nome);
				gotoxy(35,10);
				printf("Telefone: %s",A.Telefone);
				gotoxy(35,11);
				printf("#===============================#");
				cont++;
				getch();
			}
		}
		else 
		if(cont == 1)
		{
			if(A.Status == 1)
			{
				gotoxy(35,14);
				printf("#===============================#");
				gotoxy(35,15);
				printf("CPF: %s",A.CPF);
				gotoxy(35,16);
				printf("Nome: %s",A.Nome);
				gotoxy(35,17);
				printf("Telefone: %s",A.Telefone);
				gotoxy(35,18);
				printf("#===============================#");
				cont++;	
				getch();			
			}	
		}
		if(cont == 2)
		{
			LimpaTela();
			gotoxy(38,6); 
			printf("### LISTAR CLIENTES POR ORDEM DO CPF ###");
			cont=0;
		}
		fread(&A,sizeof(TpCliente),1,Ptr);
	}	
	if(flag == 0)
	{
		gotoxy(13,23);
		printf("NAO HA DADOS CADASTRADOS !!!");
		getch();
	}
	fclose(Ptr);
}

void ListarCarroModelo(void)
{
	TpCarro A;
	FILE *Ptr = fopen("Carros.dat","rb+");
	int cont,flag=0;
	LimpaTela();
	gotoxy(38,6);
	printf("### LISTAR CARROS POR ORDEM DO MODELO ###");
	BubbleSortCarro(Ptr);
	cont = 0;
	rewind(Ptr);
	fread(&A,sizeof(TpCarro),1,Ptr);
	while(!feof(Ptr))
	{
		if(cont == 0)
		{
			if(A.Status == 1)
			{
				flag=1;
				gotoxy(35,7);
				printf("#===============================#");
				gotoxy(35,8);
				printf("Codigo: %d",A.Cod);
				gotoxy(35,9);
				printf("Modelo: %s",A.Modelo);
				gotoxy(35,10);
				printf("Categoria: %s",A.Categoria);
				gotoxy(35,11);
				printf("Preco Diaria: %.2f",A.Preco);
				gotoxy(35,12);
				printf("#===============================#");
				cont++;
				getch();
			}
		}
		else
		if(cont == 1)
		{
			if(A.Status == 1)
			{
				gotoxy(35,14);
				printf("#===============================#");
				gotoxy(35,15);
				printf("Codigo: %d",A.Cod);
				gotoxy(35,16);
				printf("Modelo: %s",A.Modelo);
				gotoxy(35,17);
				printf("Categoria: %s",A.Categoria);
				gotoxy(35,18);
				printf("Preco Diaria: %.2f",A.Preco);
				gotoxy(35,19);
				printf("#===============================#");
				cont++;
				getch();
			}
		}
		if(cont == 2)
		{
			LimpaTela();
			gotoxy(38,6);
			printf("### LISTAR CARROS POR ORDEM DO MODELO ###");
			cont = 0;
		}
		fread(&A,sizeof(TpCarro),1,Ptr);
	}
	SelectionSortCarro(Ptr);
	if(flag==0)
	{
		gotoxy(13,23);
		printf("NAO HA DADOS CADASTRADOS !!!");
		getch();
	}
	fclose(Ptr);
}

void ListarCarroCod(void)
{
	TpCarro A;
	FILE *Ptr = fopen("Carros.dat","rb");
	int cont,flag=0;
	LimpaTela();
	gotoxy(38,6);
	printf("### LISTAR CARROS POR ORDEM DO CODIGO ###");
	cont = 0;
	fread(&A,sizeof(TpCarro),1,Ptr);
	while(!feof(Ptr))
	{
		if(cont == 0)
		{
			if(A.Status == 1)
			{
				flag=1;
				gotoxy(35,7);
				printf("#===============================#");
				gotoxy(35,8);
				printf("Codigo: %d",A.Cod);
				gotoxy(35,9);
				printf("Modelo: %s",A.Modelo);
				gotoxy(35,10);
				printf("Categoria: %s",A.Categoria);
				gotoxy(35,11);
				printf("Preco Diaria: %.2f",A.Preco);
				gotoxy(35,12);
				printf("#===============================#");
				cont++;
				getch();
			}
		}
		else
		if(cont == 1)
		{
			if(A.Status == 1)
			{
				gotoxy(35,14);
				printf("#===============================#");
				gotoxy(35,15);
				printf("Codigo: %d",A.Cod);
				gotoxy(35,16);
				printf("Modelo: %s",A.Modelo);
				gotoxy(35,17);
				printf("Categoria: %s",A.Categoria);
				gotoxy(35,18);
				printf("Preco Diaria: %.2f",A.Preco);
				gotoxy(35,19);
				printf("#===============================#");
				cont++;
				getch();
			}
		}
		if(cont == 2)
		{
			LimpaTela();
			gotoxy(38,6);
			printf("### LISTAR CARROS POR ORDEM DO CODIGO ###");
			cont = 0;
		}
		fread(&A,sizeof(TpCarro),1,Ptr);
	}
	if(flag == 0)
	{
		gotoxy(13,23);
		printf("NAO HA DADOS CADASTRADOS !!!");
		getch();
	}
	fclose(Ptr);
}

void ListarLocacao(void)
{
	TpLocacao A;
	FILE *Ptr = fopen("Locacoes.dat","rb");
	int cont,flag=0;
	LimpaTela();
	gotoxy(47,6);
	printf("### LISTAR LOCACOES ###");
	cont = 0;
	fread(&A,sizeof(TpLocacao),1,Ptr);
	while(!feof(Ptr))
	{
		if(cont == 0)
		{
			if(A.Status == 1)
			{
				flag = 1;
				gotoxy(35,7);
				printf("#===============================#");
				gotoxy(35,8);
				printf("CPF Cliente:%s",A.CPF);
				gotoxy(35,9);
				printf("Codigo Carro:%d",A.CodCar);
				gotoxy(35,10);
				printf("Quantidade de dias: %d",A.Qtde);
				gotoxy(35,11);
				printf("Preco Final:%.2f",A.Preco);
				gotoxy(35,12);
				printf("#===============================#");
				cont++;
				getch();
			}
		}
		else
		if(cont == 1)
		{
			if(A.Status == 1)
			{
				gotoxy(35,14);
				printf("#===============================#");
				gotoxy(35,15);
				printf("CPF Cliente:%s",A.CPF);
				gotoxy(35,16);
				printf("Codigo Carro:%d",A.CodCar);
				gotoxy(35,17);
				printf("Quantidade de dias: %d",A.Qtde);
				gotoxy(35,18);
				printf("Preco Final:%.2f",A.Preco);
				gotoxy(35,19);
				printf("#===============================#");
				cont++;
				getch();
			}
		}
		if(cont == 2)
		{
			LimpaTela();
			gotoxy(47,6);
			printf("### LISTAR LOCACOES ###");
			cont = 0;
		}
		fread(&A,sizeof(TpLocacao),1,Ptr);
	}
	if(flag == 0)
	{
		gotoxy(13,23);
		printf("NAO HA DADOS CADASTRADOS !!!");
		getch();
	}
	fclose(Ptr);
}

void Relatorio1(void)
{
	TpCliente A;
	TpLocacao L;
	FILE *Ptr = fopen("Clientes.dat","rb");
	FILE *PtrLoca = fopen("Locacoes.dat","rb");
	int pos,cont,qtd=0,flag=0;
	LimpaTela();
	gotoxy(35,6);
	printf("### RELATORIO CLIENTES COM + DE 3 LOCACOES ###");
	fread(&A,sizeof(TpCliente),1,Ptr);
	while(!feof(Ptr))
	{
		cont=0;
		if(A.Status == 1)
		{
			rewind(PtrLoca);
			fread(&L,sizeof(TpLocacao),1,PtrLoca);
			while(!feof(PtrLoca))
			{
				if(strcmp(L.CPF,A.CPF)==0 && L.Status == 1)
					cont++;
				fread(&L,sizeof(TpLocacao),1,PtrLoca);
			}
		}
		if(cont > 3)
		{
			flag=1;
			if(qtd == 0)
			{
				gotoxy(35,7);
				printf("CPF: %s",A.CPF);
				gotoxy(35,8);
				printf("Nome: %s",A.Nome);
				gotoxy(35,9);
				printf("Telefone: %s",A.Telefone);
				gotoxy(35,10);
				printf("Quantidade de Locacoes: %d",cont);
				qtd++;
			}
			else
			if(qtd == 1)
			{
				gotoxy(35,12);
				printf("CPF: %s",A.CPF);
				gotoxy(35,13);
				printf("Nome: %s",A.Nome);
				gotoxy(35,14);
				printf("Telefone: %s",A.Telefone);
				gotoxy(35,15);
				printf("Quantidade de Locacoes: %d",cont);
				qtd++;
			}
			else
			if(qtd == 2)
			{
				gotoxy(35,17);
				printf("CPF: %s",A.CPF);
				gotoxy(35,18);
				printf("Nome: %s",A.Nome);
				gotoxy(35,19);
				printf("Telefone: %s",A.Telefone);
				gotoxy(35,20);
				printf("Quantidade de Locacoes: %d",cont);
				qtd++;
			}
			getch();
		}
		if(qtd == 3)
		{
			LimpaTela();
			gotoxy(35,6);
			printf("### RELATORIO CLIENTES COM + DE 3 LOCACOES ###");
			qtd=0;
		}
		fread(&A,sizeof(TpCliente),1,Ptr);
	}
	if(flag==0)
	{
		gotoxy(13,23);
		printf("Nao ha Clientes com mais de 3 Locacoes !!!");
		getch();	
	}
	fclose(Ptr);
	fclose(PtrLoca);
}

void Relatorio2(void)
{
	TpCarro A;
	FILE *Ptr = fopen("Carros.dat","rb");
	int qtde=0,flag=0;
	char Cate[15];
	LimpaTela();
	gotoxy(36,6);
	printf("### LISTAR CARROS PELA CATEGORIA ESCOLHIDA ###");
	gotoxy(35,7);
	printf("Categoria Desejada: ");
	fflush(stdin);
	gets(Cate);
	fread(&A,sizeof(TpCarro),1,Ptr);
	while(!feof(Ptr))
	{
		if(stricmp(A.Categoria,Cate)==0 && A.Status == 1)
		{
			flag=1;
			if(qtde == 0)
			{
				gotoxy(35,9);
				printf("Codigo: %d",A.Cod);
				gotoxy(35,10);
				printf("Categoria: %s",A.Categoria);
				gotoxy(35,11);
				printf("Modelo: %s",A.Modelo);
				gotoxy(35,12);
				printf("Preco Diaria: %.2f",A.Preco);
				qtde++;
			}
			else
			if(qtde == 1)
			{
				gotoxy(35,14);
				printf("Codigo: %d",A.Cod);
				gotoxy(35,15);
				printf("Categoria: %s",A.Categoria);
				gotoxy(35,16);
				printf("Modelo: %s",A.Modelo);
				gotoxy(35,17);
				printf("Preco Diaria: %.2f",A.Preco);
				qtde++;	
			}
			getch();
		}
		if(qtde == 2)
		{
			gotoxy(36,6);
			printf("### LISTAR CARROS PELA CATEGORIA ESCOLHIDA ###");
			gotoxy(35,7);
			printf("Categoria Desejada: ");
			qtde=0;
		}
		fread(&A,sizeof(TpCarro),1,Ptr);
	}
	if(flag == 0)
	{
		gotoxy(13,23);
		printf("Nao ha Carro Cadastrado com essa Categoria !!!");
		getch();
	}
	fclose(Ptr);
}

void Relatorio3(void)
{
	TpLocacao A;
	FILE *Ptr = fopen("Locacoes.dat","rb");
	int qtde=0,flag=0;
	float limite;
	LimpaTela();
	gotoxy(35,6);
	printf("### RELATORIO LOCACOES MAIORES QUE O LIMITE ###");
	gotoxy(35,7);
	printf("Informe um Limite: ");
	scanf("%f",&limite);
	fread(&A,sizeof(TpLocacao),1,Ptr);
	while(!feof(Ptr))
	{
		if(A.Preco > limite && A.Status == 1)
		{
			flag=1;
			if(qtde == 0)
			{
				gotoxy(35,8);
				printf("CPF: %s",A.CPF);
				gotoxy(35,9);
				printf("Codigo: %d",A.CodCar);
				gotoxy(35,10);
				printf("Dias: %d",A.Qtde);
				gotoxy(35,11);
				printf("Preco Final: %.2f",A.Preco);
				qtde++;
			}
			else
			if(qtde == 1)
			{
				gotoxy(35,13);
				printf("CPF: %s",A.CPF);
				gotoxy(35,14);
				printf("Codigo: %d",A.CodCar);
				gotoxy(35,15);
				printf("Dias: %d",A.Qtde);
				gotoxy(35,16);
				printf("Preco Final: %.2f",A.Preco);
				qtde++;
			}
			getch();
		}
		if(qtde == 2)
		{
			LimpaTela();
			gotoxy(35,6);
			printf("### RELATORIO LOCACOES MAIORES QUE O LIMITE ###");
			gotoxy(35,7);
			printf("Informe um Limite: ");
			qtde =0;
		}
		fread(&A,sizeof(TpLocacao),1,Ptr);
	}
	if(flag == 0)
	{
		gotoxy(13,23);
		printf("Nao ha Nenhuma Locacao com Valor Maior que o Informado!!!");
		getch();
	}
	fclose(Ptr);
}

void Relatorio4(void)
{
	TpCliente A;
	TpCarro B;
	TpLocacao C;
	FILE *PtrCli = fopen("Clientes.dat","rb");
	FILE *PtrCar = fopen("Carros.dat","rb");
	FILE *PtrLoca = fopen("Locacoes.dat","rb");
	int qtde=0,pos,flag=0;
	LimpaTela();
	gotoxy(46,6);
	printf("### RELATORIO GERAL ###");
	fread(&A,sizeof(TpCliente),1,PtrCli);
	while(!feof(PtrCli))
	{
		rewind(PtrLoca);
		fread(&C,sizeof(TpLocacao),1,PtrLoca);
		while(!feof(PtrLoca))
		{
			if(strcmp(C.CPF,A.CPF)==0 && C.Status == 1)
			{
				pos = BuscaBinariaCarro(PtrCar,C.CodCar);
				if(pos != -1)
				{
					flag=1;
					fseek(PtrCar,pos,0);
					fread(&B,sizeof(TpCarro),1,PtrCar);
					if(qtde == 0)
					{
						gotoxy(35,7);
						printf("Nome:%s  CPF: %s",A.Nome,A.CPF);
						gotoxy(35,8);
						printf("Telefone: %s",A.Telefone);
						gotoxy(35,10);
						printf("Modelo:%s  Categoria:%s",B.Modelo,B.Categoria);
						gotoxy(35,11);
						printf("Preco Diaria:%.2f",B.Preco);
						gotoxy(35,12);
						printf("Dias:%d  Preco Final:%.2f",C.Qtde,C.Preco);
						qtde++;
					}
					else
					if(qtde == 1)
					{
						gotoxy(35,14);
						printf("Modelo:%s  Categoria:%s",B.Modelo,B.Categoria);
						gotoxy(35,15);
						printf("Preco Diaria:%.2f",B.Preco);
						gotoxy(35,16);
						printf("Dias:%d  Preco Final:%.2f",C.Qtde,C.Preco);
						qtde++;
					}
					else
					if(qtde == 2)
					{
						gotoxy(35,18);
						printf("Modelo:%s  Categoria:%s",B.Modelo,B.Categoria);
						gotoxy(35,19);
						printf("Preco Diaria:%.2f",B.Preco);
						gotoxy(35,20);
						printf("Dias:%d  Preco Final:%.2f",C.Qtde,C.Preco);
						qtde++;
					}
					getch();
				}
			}
			if(qtde == 3)
			{
				LimpaTela();
				gotoxy(46,6);
				printf("### RELATORIO GERAL ###");
				qtde=0;
			}
			fread(&C,sizeof(TpLocacao),1,PtrLoca);
		}
		LimpaTela();
		gotoxy(46,6);
		printf("### RELATORIO GERAL ###");
		qtde=0;
		fread(&A,sizeof(TpCliente),1,PtrCli);
	}
	if(flag==0)
	{
		gotoxy(13,23);
		printf("Nao ha Locacoes Cadastradas!!!");
		getch();
	}
	fclose(PtrCli);
	fclose(PtrCar);
	fclose(PtrLoca);
}

void ExclusaoFisicaClientes(void)
{
	TpCliente A;
	FILE *Ptr = fopen("Clientes.dat","rb");
	FILE *PtrTemp = fopen("Temp.dat","wb");
	fread(&A,sizeof(TpCliente),1,Ptr);
	while(!feof(Ptr))
	{
		if(A.Status == 1)
			fwrite(&A,sizeof(TpCliente),1,PtrTemp);
		fread(&A,sizeof(TpCliente),1,Ptr);
	}
	fclose(Ptr);
	fclose(PtrTemp);
	remove("Clientes.dat");
	rename("Temp.dat","Clientes.dat");
}

void ExclusaoFisicaCarros(void)
{
	TpCarro A;
	FILE *Ptr = fopen("Carros.dat","rb");
	FILE *PtrTemp = fopen("Temp.dat","wb");
	fread(&A,sizeof(TpCarro),1,Ptr);
	while(!feof(Ptr))
	{
		if(A.Status == 1)
			fwrite(&A,sizeof(TpCarro),1,PtrTemp);
		fread(&A,sizeof(TpCarro),1,Ptr);
	}
	fclose(Ptr);
	fclose(PtrTemp);
	remove("Carros.dat");
	rename("Temp.dat","Carros.dat");
}

void ExclusaoFisicaLocacoes(void)
{
	TpLocacao A;
	FILE *Ptr = fopen("Locacoes.dat","rb");
	FILE *PtrTemp = fopen("Temp.dat","wb");
	fread(&A,sizeof(TpLocacao),1,Ptr);
	while(!feof(Ptr))
	{
		if(A.Status == 1)
			fwrite(&A,sizeof(TpLocacao),1,PtrTemp);
		fread(&A,sizeof(TpLocacao),1,Ptr);
	}
	fclose(Ptr);
	fclose(PtrTemp);
	remove("Locacoes.dat");
	rename("Temp.dat","Locacoes.dat");
}

void Cadastros(void)
{
	char op;
	do
	{
		LimpaMenu();
		LimpaTela();
		op = MenuCadastro();
		switch(op)
		{
			case 'A':
				CadastrarCliente();
				break;
			
			case 'B':
				CadastrarCarro();
				break;
			
			case 'C':
				CadastrarLocacao();
				break;
		}	
	}while(op!=27);
}

void Exclusoes(void)
{
	char op;
	do
	{
		LimpaMenu();
		LimpaTela();
		op = MenuExclusao();
		switch(op)
		{
			case 'A':
				ExcluirCliente();
				break;
			
			case 'B':
				ExcluirCarro();
				break;
			
			case 'C':
				ExcluirLocacao();
				break;
		}
	}while(op!=27);
}

void Alteracoes(void)
{
	char op;
	do
	{
		LimpaMenu();
		LimpaTela();
		op = MenuAlteracao();
		switch(op)
		{
			case 'A':
				AlterarCliente();
				break;
			
			case 'B':
				AlterarCarro();
				break;
			
			case 'C':
				AlterarLocacao();
				break;
		}
	}while(op!=27);
}

void Listagens(void)
{
	char op;
	do
	{
		LimpaMenu();
		LimpaTela();
		op = MenuListagens();
		switch(op)
		{
			case 'A':
				ListarCliente();
				break;
			
			case 'B':
				ListarCarroModelo();
				break;
			
			case 'C':
				ListarCarroCod();
				break;
			
			case 'D':
				ListarLocacao();
				break;
		}
	}while(op!=27);
}

void Relatorios(void)
{
	char op;
	do
	{
		LimpaMenu();
		LimpaTela();
		op = MenuRelatorios();
		switch(op)
		{
			case 'A':
				Relatorio1();
				break;
			
			case 'B':
				Relatorio2();
				break;
			
			case 'C':
				Relatorio3();
				break;
			
			case 'D':
				Relatorio4();
				break;
		}
	}while(op!=27);
}

int main()
{
	char op;
	CriarArquivos();
	do
	{
		LimpaMenu();
		LimpaTela();
		op = MenuPrincipal();
		switch(op)
		{
			case 'A':
				Cadastros();
				break;
			
			case 'B':
				Exclusoes();
				break;
			
			case 'C':
				Alteracoes();
				break;
			
			case 'D':
				Listagens();
				break;
			
			case 'E':
				Relatorios();
				break;
		}
	}while(op!=27);
	ExclusaoFisicaClientes();
	ExclusaoFisicaCarros();
	ExclusaoFisicaLocacoes();
	return 0;
}
