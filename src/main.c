#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct conway_tab {
    int n ; 
    int **tab ; 
} ; 

void init_conway(struct conway_tab* tab){
    int n = tab->n ;
    for(int row = 0 ; row < n ; row++){
        tab->tab[row] = (int*) malloc(100*sizeof(int)) ; 
        for(int col = 0 ; col < 100 ; col++){
            tab->tab[row][col] = 0 ; 
        }
    }
    tab->tab[0][0] = 1 ; 
    tab->tab[1][0] = 1 ;
    tab->tab[1][1] = 1 ;  
}

void calcul_conway(struct conway_tab* tab_mat){
    int n = tab_mat->n ; 
    for(int row = 0 ; row < (n-1) ; row++){
        
        int flag_zero = 0 ;
        int col = 0 ;
        int count_one =  0 ;
        int count_two = 0 ;
        int offset_col = 0 ; 
        while(flag_zero == 0){
            int current_value = tab->mat[row][col] ;
            if(current_value == 1){
                if(count_two != 0){ 
                    tab->mat[row][offset_col] = count_two ; 
                    offset_col = offset_col + 1 ; 
                    tab->mat[row][offset_col] = 2 ; 
                    offset_col = offset_col + 1 ; 
                    count_two = 0 ; 
                }
                count_one = count_one + 1 ; 
            }
            if(current_value == 2){
                if(count_one != 0){
                    tab_mat->mat[row][offset_col] = count_one ;
                    offset_col = offset_col + 1 ; 
                    tab_mat->mat[row][offset_col] = 1 ;
                    offset_col = offset_col + 1 ;  
                    count_one = 0 ; 
                }
                count_two = count_two + 1 ;  
            }
            if(current_value == 0){
                //On verifie la valeur d'avant
                if(count_one != 0){
                    //C'était un
                    tab_mat[row][offset_col] = count_one ;
                    offset_col = offset_col + 1 ;  
                    tab[row][offset_col] = 1 ; 
                    offset_col = offset_col + 1 ;
                }
                flag_zero = 1 ; 
                break ; 
            }
            col = col + 1 ; 
        }     
    }
}

void display_conway(struct conway_tab* tab){
    char payload[500] ; 
    memset(payload, 0, 100) ; 
    int n = tab->n ; 
     int offset_col = 0 ; 
    for(int row = 0 ; row < n ; row++){
        int zero_flag = 0 ; 
        strcat(payload, "\r\n| ") ;
        offset_col = 0 ; 
        while(zero_flag == 0){
            int current_value = tab->tab[row][offset_col] ;  
            if(current_value == 0){
                zero_flag = 1 ;
                break ;  
            }else {
                if(current_value != 0){
                    char chunk[10] ;
                    memset(chunk, 0, 10) ;
                    sprintf(chunk, "%d", current_value);
                    strcat(payload, " ") ; 
                    strcat(payload, chunk) ; 
                    strcat(payload, " ") ; 
                    offset_col = offset_col + 1 ;
                }
            }
        }
        strcat(payload, " |\r\n") ;
    }
    printf("%s", payload) ; 
}

int main(int args, char *argv[]){
    struct conway_tab *tab = (struct conway_tab*) malloc(1*sizeof(struct conway_tab)) ; 
    tab->n = 3 ; 
    tab->tab = (int**) malloc(tab->n * sizeof(int)) ; 
    init_conway((struct conway_tab*) tab) ;
    display_conway((struct conway_tab*) tab) ;  
    return 0 ; 
}