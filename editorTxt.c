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
    Editor *novoEditor = malloc(sizeof(Editor));

    if (novoEditor == NULL)
    {
        return NULL;
    }

    novoEditor->primeiraLinha = NULL;
    novoEditor->linhaCursor = NULL;
    novoEditor->totalLinhas = 0;
    novoEditor->ultimaAccao = SEM_INS;
    novoEditor->linhaMexida = NULL;
    novoEditor->cursorAntes = NULL;

    return novoEditor;
}

void destruirEditor(Editor *e)
{
    Linha *atualLine;
    Linha *nextLine;

    if (e == NULL)
    {
        return;
    }

    atualLine = e->primeiraLinha;
    while (atualLine != NULL)
    {
        nextLine = atualLine->deBaixo;
        free(atualLine);
        atualLine = nextLine;
    }

    resetUltimaAccao(e);
    free(e);
}

int inserirAcima(Editor *e, char *txt)
{
    Linha *novaLine;
    Linha *linhaDoCursor;

    if (e == NULL || txt == NULL)
    {
        return 0;
    }

    novaLine = criarLinha(txt);
    if (novaLine == NULL)
    {
        return 0;
    }

    resetUltimaAccao(e);
    linhaDoCursor = e->linhaCursor;
    e->cursorAntes = linhaDoCursor;

    if (linhaDoCursor == NULL)
    {
        e->primeiraLinha = novaLine;
    }
    else
    {
        novaLine->deBaixo = linhaDoCursor;
        novaLine->deCima = linhaDoCursor->deCima;

        if (linhaDoCursor->deCima != NULL)
        {
            linhaDoCursor->deCima->deBaixo = novaLine;
        }
        else
        {
            e->primeiraLinha = novaLine;
        }

        linhaDoCursor->deCima = novaLine;
    }

    e->linhaCursor = novaLine;
    e->totalLinhas++;
    e->ultimaAccao = INSERCAO;
    e->linhaMexida = novaLine;

    return 1;
}

int inserirAbaixo(Editor *e, char *txt)
{
    Linha *novaLine;
    Linha *linhaDoCursor;

    if (e == NULL || txt == NULL)
    {
        return 0;
    }

    novaLine = criarLinha(txt);
    if (novaLine == NULL)
    {
        return 0;
    }

    resetUltimaAccao(e);
    linhaDoCursor = e->linhaCursor;
    e->cursorAntes = linhaDoCursor;

    if (linhaDoCursor == NULL)
    {
        e->primeiraLinha = novaLine;
    }
    else
    {
        novaLine->deCima = linhaDoCursor;
        novaLine->deBaixo = linhaDoCursor->deBaixo;

        if (linhaDoCursor->deBaixo != NULL)
        {
            linhaDoCursor->deBaixo->deCima = novaLine;
        }

        linhaDoCursor->deBaixo = novaLine;
    }

    e->linhaCursor = novaLine;
    e->totalLinhas++;
    e->ultimaAccao = INSERCAO;
    e->linhaMexida = novaLine;

    return 1;
}

void imprimir(Editor *e)
{
    Linha *atualLine;
    int numLinha = 1;

    if (e == NULL)
    {
        return;
    }

    printf("\n========== EDITOR ==========\n");
    printf("Linhas: %d\n\n", e->totalLinhas);

    if (e->primeiraLinha == NULL)
    {
        printf("   Nada escrito ainda.\n");
    }

    atualLine = e->primeiraLinha;
    while (atualLine != NULL)
    {
        if (atualLine == e->linhaCursor)
        {
            printf(" > %d | %s\n", numLinha, atualLine->texto);
        }
        else
        {
            printf("   %d | %s\n", numLinha, atualLine->texto);
        }

        atualLine = atualLine->deBaixo;
        numLinha++;
    }

    printf("============================\n");
}

int deleteLinhaActual(Editor *e)
{
    Linha *linhaOut;

    if (e == NULL || e->linhaCursor == NULL)
    {
        return 0;
    }

    linhaOut = e->linhaCursor;
    resetUltimaAccao(e);

    tirarLinhaDaLista(e, linhaOut);

    if (linhaOut->deBaixo != NULL)
    {
        e->linhaCursor = linhaOut->deBaixo;
    }
    else
    {
        e->linhaCursor = linhaOut->deCima;
    }

    e->totalLinhas--;

    e->ultimaAccao = REMOCAO;
    e->linhaMexida = linhaOut;
    e->cursorAntes = linhaOut;

    return 1;
}

int desfazer(Editor *e)
{
    Linha *linhaUndo;

    if (e == NULL || e->ultimaAccao == SEM_INS || e->linhaMexida == NULL)
    {
        return 0;
    }

    linhaUndo = e->linhaMexida;

    if (e->ultimaAccao == INSERCAO)
    {
        tirarLinhaDaLista(e, linhaUndo);
        free(linhaUndo);
        e->totalLinhas--;
        e->linhaCursor = e->cursorAntes;
    }
    else if (e->ultimaAccao == REMOCAO)
    {
        if (linhaUndo->deCima != NULL)
        {
            linhaUndo->deCima->deBaixo = linhaUndo;
        }
        else
        {
            e->primeiraLinha = linhaUndo;
        }

        if (linhaUndo->deBaixo != NULL)
        {
            linhaUndo->deBaixo->deCima = linhaUndo;
        }

        e->totalLinhas++;
        e->linhaCursor = linhaUndo;
    }

    e->ultimaAccao = SEM_INS;
    e->linhaMexida = NULL;
    e->cursorAntes = NULL;

    return 1;
}

int moverParaCima(Editor *e)
{
    if (e==NULL || e->linhaCursor == NULL|| e->linhaCursor->deCima==NULL)
       return 0;
    e->linhaCursor = e->linhaCursor->deCima;
    return 1;
}

int moverParaBaixo(Editor *e)
{
    if (e == NULL || e->linhaCursor-> == NULL || e->linhaCursor->deBaixo == NULL)
        return 0;
    e->linhaCursor = e->linhaCursor->deBaixo;
    return 1;
}

int editarLinhaActual(Editor *e, char *txt)
{
    if (e == NULL || e->linhaCursor == NULL || txt == NULL)
        return 0;
    strncpy(e->linhaCursor->texto, txt, MAXIMO_DE_TEXTO - 1);
    e->linhaCursor->texto[MAXIMO_DE_TEXTO - 1] = '\0';
    return 1;
}

int duplicarLinhaActual(Editor *e)
{
    if (e == NULL || e->linhaCursor == NULL)
        return 0;
    return inserirAbaixo(e, e->linhaCursor->texto);
}

int switchComLinhaSeguinte(Editor * e)
{
    char aux[MAXIMO_DE_TEXTO];
      if(e== NULL || e->linhaCursor==NULL|| e->linhaCursor->deBaixo == NULL){
          return 0;
      } 
    strcpy(aux, e->linhaCursor->texto);
    strcpy(e->linhaCursor->texto, e->linhaCursor->deBaixo->texto);
    strcpy(e->linhaCursor->deBaixo->texto, aux);

    e->linhaCursor= e->linhaCursor->deBaixo;
    
          
    
    return 1;
}
