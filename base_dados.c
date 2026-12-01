#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXSTR 256
#define FICHEIRO "basededados.dat"

/* cada registo tem sempre o mesmo tamanho no ficheiro binário,
   e por isso o registo com o ID i começa na posição i * sizeof(Contacto) */
typedef struct
{
    char nome[MAXSTR];
    char email[MAXSTR];
    char telefone[MAXSTR];
    char cidade[MAXSTR];
    char descricao[MAXSTR];
} Contacto;

/* mostra a pergunta e lê a resposta com fgets, tirando o \n do fim,
   e devolve 0 se o stdin acabou para o programa poder terminar */
int LerTexto(char *pergunta, char *texto)
{
    printf("%s", pergunta);
    if (fgets(texto, MAXSTR, stdin) == NULL)
        return 0;
    texto[strcspn(texto, "\n")] = 0;
    return 1;
}

int LerInteiro(char *pergunta)
{
    char texto[MAXSTR];
    if (!LerTexto(pergunta, texto))
        return -1;
    return atoi(texto);
}

void PedirContacto(Contacto *c)
{
    LerTexto("Nome: ", c->nome);
    LerTexto("Email: ", c->email);
    LerTexto("Telefone: ", c->telefone);
    LerTexto("Cidade: ", c->cidade);
    LerTexto("Descrição: ", c->descricao);
}

// o número de registos é o tamanho do ficheiro a dividir pelo tamanho de um registo
int NumeroRegistos()
{
    FILE *f;
    long tamanho;
    f = fopen(FICHEIRO, "rb");
    if (f == NULL)
        return 0;
    fseek(f, 0, SEEK_END);
    tamanho = ftell(f);
    fclose(f);
    return tamanho / sizeof(Contacto);
}

int Menu()
{
    printf("\n#########################\n");
    printf("# Menu: #\n");
    printf("#########################\n");
    printf("# 1 | LISTAR registos #\n");
    printf("# 2 | ADICIONAR registo #\n");
    printf("# 3 | VER registo #\n");
    printf("# 4 | EDITAR registo #\n");
    printf("#########################\n");
    return LerInteiro("Opção: ");
}

void Listar()
{
    FILE *f;
    Contacto c;
    int id = 0;
    printf("\n########\n# Lista:\n########\n");
    f = fopen(FICHEIRO, "rb");
    if (f != NULL)
    {
        while (fread(&c, sizeof(Contacto), 1, f) == 1)
        {
            printf("# %d | %s\n", id, c.nome);
            id++;
        }
        fclose(f);
    }
    printf("########\n");
}

// o modo "ab" acrescenta sempre no fim e cria o ficheiro se ainda não existir
void Adicionar()
{
    FILE *f;
    Contacto c;
    PedirContacto(&c);
    f = fopen(FICHEIRO, "ab");
    if (f == NULL)
    {
        printf("Erro ao abrir o ficheiro %s\n", FICHEIRO);
        return;
    }
    fwrite(&c, sizeof(Contacto), 1, f);
    fclose(f);
}

/* pede o ID e confirma que existe antes de se ir ao ficheiro,
   e devolve -1 quando não existe para quem chama não continuar */
int PedirID()
{
    int id = LerInteiro("ID: ");
    if (id < 0 || id >= NumeroRegistos())
    {
        printf("ID inexistente\n");
        return -1;
    }
    return id;
}

// salta diretamente para o registo pedido sem ler os anteriores
void Ver()
{
    FILE *f;
    Contacto c;
    int id = PedirID();
    if (id < 0)
        return;
    f = fopen(FICHEIRO, "rb");
    if (f == NULL)
        return;
    fseek(f, id * (long) sizeof(Contacto), SEEK_SET);
    fread(&c, sizeof(Contacto), 1, f);
    fclose(f);
    printf("\n#############\n");
    printf("# Nome | %s\n", c.nome);
    printf("# Email | %s\n", c.email);
    printf("# Telefone | %s\n", c.telefone);
    printf("# Cidade | %s\n", c.cidade);
    printf("# Descrição | %s\n", c.descricao);
    printf("#############\n");
}

/* o modo "r+b" permite ler e escrever sem apagar o ficheiro,
   e assim só o registo editado é escrito por cima do antigo */
void Editar()
{
    FILE *f;
    Contacto c;
    int id = PedirID();
    if (id < 0)
        return;
    PedirContacto(&c);
    f = fopen(FICHEIRO, "r+b");
    if (f == NULL)
    {
        printf("Erro ao abrir o ficheiro %s\n", FICHEIRO);
        return;
    }
    fseek(f, id * (long) sizeof(Contacto), SEEK_SET);
    fwrite(&c, sizeof(Contacto), 1, f);
    fclose(f);
}

int main()
{
    int opcao;
    /* o menu repete-se enquanto for escolhida uma opção válida,
       e qualquer outra resposta, ou o fim do stdin, termina o programa */
    do
    {
        opcao = Menu();
        if (opcao == 1)
            Listar();
        else if (opcao == 2)
            Adicionar();
        else if (opcao == 3)
            Ver();
        else if (opcao == 4)
            Editar();
    } while (opcao >= 1 && opcao <= 4);
    printf("\n");
    return 0;
}
