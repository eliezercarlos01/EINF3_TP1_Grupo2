#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "editorTxt.h"


Linha * criarLinha(char *txt)
{
    Linha *novaLine = malloc(sizeof(Linha));

    if (novaLine == NULL)
    {
        return NULL;
    }

    strncpy(novaLine->texto, txt, MAXIMO_DE_TEXTO - 1);
    novaLine->texto[MAXIMO_DE_TEXTO - 1] = '\0';
    novaLine->deCima = NULL;
    novaLine->deBaixo = NULL;

    return novaLine;
}

void resetUltimaAccao(Editor *e)
{
    if (e->ultimaAccao == REMOCAO && e->linhaMexida != NULL)
    {
        free(e->linhaMexida);
    }

    e->ultimaAccao = SEM_INS;
    e->linhaMexida = NULL;
    e->cursorAntes = NULL;
}

void tirarLinhaDaLista(Editor *e, Linha *linhaOut)
{
    if (linhaOut->deCima != NULL)
    {
        linhaOut->deCima->deBaixo = linhaOut->deBaixo;
    }
    else
    {
        e->primeiraLinha = linhaOut->deBaixo;
    }

    if (linhaOut->deBaixo != NULL)
    {
        linhaOut->deBaixo->deCima = linhaOut->deCima;
    }
}

Editor * criarEditor(void)
{
    Editor *e = malloc(sizeof(Editor));
}

void destruirEditor(Editor *e)
{

}

int inserirAcima(Editor *e, char *txt)
{
    return 0;
}

int inserirAbaixo(Editor *e,char *txt)
{
    return 0;
}

void imprimir(Editor *e)
{

}

int deleteLinhaActual(Editor *e)
{
    return 0;
}

int desfazer(Editor *e)
{
    return 0;
}

int moverParaCima(Editor *e)
{
    return 0;
}

int moverParaBaixo(Editor *e)
{
    return 0;
}

int editarLinhaActual(Editor *e, char *txt)
{
    return 0;
}

int duplicarLinhaActual(Editor *e)
{
    return 0;
}

int switchComLinhaSeguinte(Editor * e)
{
    return 0;
}
