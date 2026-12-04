#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "editorTxt.h"

int main(){
setlocale(LC_ALL, "");     
printf("CAISTE\n");
  
    Editor *edt = criarEditor();
      if(edt==NULL){
           printf("Erro ao criar o seu editor de texto.\n");
          return 1;
      }
          int opcao;
    char texto[MAXIMO_DE_TEXTO];
    do {
        printf("========== DOCUMENTO ==========\n");
        imprimir(edt);
        printf("==================================\n");
        printf("1. Inserir linha antes\n");
        printf("2. Inserir linha depois\n");
        printf("3. Mover para cima\n");
        printf("4. Mover para baixo\n");
        printf("5. Apagar linha actual\n");
        printf("6. Editar linha actual\n");
        printf("7. Duplicar linha actual\n");
        printf("8. Trocar com a linha seguinte\n");
        printf("9. Desfazer\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar();

 switch (opcao) {
     case 1:
         printf("Digite o texto da nova linha: ");
             fgets(texto, sizeof(texto), stdin);
                 texto[strcpn(texto, "\n")]'\0';
                       if (!inserirAcima(edt, texto)){
                    printf("Operação não é possível.\n");
                   }
              break;

     case 2:
         printf("Digite o texto da nova linha: ");
             fgets(texto,sizeof(texto),stdin);
                 texto[strcspn(texto,"\n")]='\0';
                      if(!inserirAbaixo(edt, texto)){
                printf("Operação não possível. \n");
            }
             break;

        case 3:
              if (!moverParaCima(edt)){
                  printf("Operação não é possivel ( Já se encontra no topo ou documento vazio).\n");
              }
            break;
     case 4:
         if(!moverParaBaixo(edt)){
             printf("Operação não é possivel (Já se encontra no fim ou documento vazio).\n");
         }
         break;
     case 5:

         if(!deleteLinhaActual(edt)){
             printf("Operação não é possível (documento encontra-se vazio).\n");
         }
         break;
     case 6:
         printf("Digite o novo texto para a linha actual: \n");
             fgets(texto,sizeof(texto),stdin);
                 texto[strcspn(texto, "\n")]='\0';
                    if(!editarLinhaActual(edt, texto)){
             printf("Operação não é possível (documento encontra-se vazio).\n");
         }
         break;
     case 7:
         if (!duplicarLinhaActual(edt)){
             printf("Operação não é possível (documento encontra-se vazio).\n");
         }
         break;
     case 9:
         if (!desfazer(edt)) {
             printf("Operação não é possível (nada para desfazer).\n");
         }
         break;

     case 0:
         printf("A encerrar o editor\n");
         break;

     default:
         printf("Opcão invalida! tente novamnte. \n");
 }
        while (opcao !=0);
        
destruirEditor(edt);
       
        return 0;
}
