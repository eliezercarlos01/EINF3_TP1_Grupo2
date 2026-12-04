#ifndef EDITORTXT_H_INCLUDED
#define EDITORTXT_H_INCLUDED
#define MAXIMO_DE_TEXTO 256
#define SEM_INS 0
#define INSERCAO 1
#define REMOCAO 2

typedef struct linha
{
    char texto[MAXIMO_DE_TEXTO];
    struct linha *deCima;
    struct linha *deBaixo;
} Linha;

typedef struct
{
    Linha *primeiraLinha;
    Linha *linhaCursor;
    int totalLinhas;
    int ultimaAccao;
    Linha *linhaMexida;
    Linha *cursorAntes;


} Editor;

Editor * criarEditor(void);

void destruirEditor(Editor *e);

int inserirAcima(Editor *e, char *txt);

int inserirAbaixo(Editor *e,char *txt);

void imprimir(Editor *e);

int deleteLinhaActual(Editor *e);

int desfazer(Editor *e);

int moverParaCima(Editor *e);

int moverParaBaixo(Editor *e);

int editarLinhaActual(Editor *e, char *txt);

int duplicarLinhaActual(Editor *e);

int switchComLinhaSeguinte(Editor * e);




#endif // EDITORTXT_H_INCLUDED

