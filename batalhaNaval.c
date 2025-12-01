

#include <stdio.h>

void zeraMapa(int mapa[10][10], int tamanho){
    	for(int x = 0; x < tamanho; x++){
		for(int y = 0; y < tamanho; y++){
			  mapa[x][y] = 0;
		}
    }
}

void preencheMapa(int mapa[][10], int tamanho){
    int navios[10] = {5, 4, 4, 3, 3, 3, 2, 2, 2, 2};
    int orientacao;
    int posicaoX, posicaoY;
    

	for(int i = 0; i < tamanho; i++){
	    printf("\n-> (%d) Qual orientacao voce deseja colocar o navio de tamanho %d? (1-Horizontal 2-Vertical) ", i+1, navios[i]);
	    scanf("%d", &orientacao);
	    
	    while(orientacao != 1 && orientacao != 2){
	        printf("Erro! Digite uma opcao valida: ");
	        scanf("%d", &orientacao);
	    }
	    
	    printf("--> Digite a posicao X (linha) e a posicao Y (coluna) para o navio de tamanho %d: ", navios[i]);
	    scanf("%d %d", &posicaoX, &posicaoY);
	    
	    
	    if(orientacao == 1){
	     if(posicaoY < 0 || posicaoY + navios[i] > tamanho){
	         printf("O navio nao cabe nessa posicao, escolha outra!\n");
	         i--;
	         continue;
	     }
	    }else{
	         if(posicaoX < 0 || posicaoX + navios[i] > tamanho){
	         printf("O navio nao cabe nessa posicao, escolha outra!\n");
	         i--;
	         continue;
	     }
	    }

	    int livre = 0;
	    if(orientacao == 1){
	          for(int j = posicaoY; j <= posicaoY + navios[i] - 1; j++){
	               if(mapa[posicaoX][j] != 0){ //horizontal
                   livre = 1;
                   break;
	            }
	          }
	           if(livre){
	             printf("Essa posicao ja esta ocupada!\n");
	            i--;
	        }else{
	           for(int j = posicaoY; j <= posicaoY + navios[i] - 1; j++){
	                 mapa[posicaoX][j] = navios[i];
	             }
	        }
	    }else{
	            for(int j = posicaoX; j <= posicaoX + navios[i] - 1; j++){
	               if(mapa[j][posicaoY] != 0){ 
                   livre = 1;
                   break;
	            }
	          }
	           if(livre){
	             printf("Essa posicao ja esta ocupada!\n");
	            i--;
	        }else{
	           for(int j = posicaoX; j <= posicaoX + navios[i] - 1; j++){
	                 mapa[j][posicaoY] = navios[i];
	             }
	        }
	    }
	      
	}
	printf("\n");
	for(int x = 0; x< tamanho; x++){
	    for(int y = 0; y < tamanho; y++){
	        printf("[%d] ", mapa[x][y]);
	    }
		printf("\n");
	}
	printf("\n----------------------------------------------\n");
}


int batalha(int mapaAtk[][10], int mapaAdv[][10], int tamanho, int jogador, int pontos){
    int ataqueX, ataqueY;
    printf("Ataque do jogador %d: ", jogador);
    scanf("%d %d", &ataqueX, &ataqueY);
    
    while(mapaAtk[ataqueX][ataqueY] != 0){
        printf("Essa posicao ja foi atacada! Escolha outra posicao: ");
        scanf("%d %d", &ataqueX, &ataqueY);
    }
    
    if(mapaAdv[ataqueX][ataqueY] != 0 && mapaAtk[ataqueX][ataqueY] == 0){
        mapaAtk[ataqueX][ataqueY] = mapaAdv[ataqueX][ataqueY];
        pontos += 1;
    }else{
    	mapaAtk[ataqueX][ataqueY] = -1;
	}
	
 	for(int x = 0; x< tamanho; x++){
	    for(int y = 0; y < tamanho; y++){
	        printf("[%d] ", mapaAtk[x][y]);
	    }
		printf("\n");
	}
    printf("\nPontos: %d", pontos);
    printf("\n--------------------------------------------\n");
    return pontos;
}


int main(){
	
	int mapaj1[10][10];
	int mapaj2[10][10];
	int pontosj1 = 0;
	
	int mapaApoioJ1[10][10];
	int mapaApoioJ2[10][10];
	int pontosj2 = 0;
	
	
	zeraMapa(mapaj1, 10);
	zeraMapa(mapaj2, 10);
	zeraMapa(mapaApoioJ1, 10);
	zeraMapa(mapaApoioJ2, 10);

	
    printf("Jogador 1 preencha o seu mapa (mapa 10x10):\n");
	preencheMapa(mapaj1, 10);
	printf("\n");

	printf("Jogador 2 preencha o seu mapa (mapa 10x10):\n");
	preencheMapa(mapaj2, 10);
	printf("\n"); 
	
	
	while(pontosj1 < 30 && pontosj2 < 30){
	pontosj1 = batalha(mapaApoioJ1, mapaj2, 10, 1,pontosj1);
	if(pontosj1 == 3){
	     printf("JOGADOR 1 VENCEU!!!"); 
	     break;
	}
	
	printf("\n");
	
	pontosj2 = batalha(mapaApoioJ2, mapaj1, 10, 2,pontosj2);
	
	if(pontosj2 == 3) {
	printf("JOGADOR 2 VENCEU!!!"); 
	break;
	}
	}
	
	
	
	return 0;
}


