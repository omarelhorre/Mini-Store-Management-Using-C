#include <stdio.h>
#include <stdlib.h>
#include<string.h>
typedef struct{
    int ref;
    char designation[20];
    float PrixUnit;
    int stock;
    int seuil;
}Produit;

void Creer_Produit(FILE* file){
    file = fopen("text.txt","w");
    if(file == NULL){
        perror("Erreur : ");
        exit(EXIT_FAILURE);
    }
    printf("fichier texte cree avec succes! tout donnes sauvegardes avant s'est ecrase.\n");
    fclose(file);
}
void Lister_Produit(FILE* file){
    file = fopen("text.txt","r");
    if(file == NULL){
        perror("Erreur : ");
        exit(EXIT_FAILURE);
    }
    int currentChar = fgetc(file);
    while (currentChar != EOF){
        printf("%c",currentChar);
        currentChar = fgetc(file); 
    }
    printf("\n");
    fclose(file);
}
void Rechercher_Produit(FILE* file){
    printf("entrer la reference : ");
    int ref;
    scanf("%d",&ref);
    Produit buff;
    file = fopen("text.txt","r");
    while(!feof(file)){
        fscanf(file,"%d %s %f %d %d", &buff.ref, buff.designation, &buff.PrixUnit, &buff.stock, &buff.seuil);
        if (buff.ref == ref) {
            printf("%d %s %f %d %d\n", buff.ref, buff.designation, buff.PrixUnit, buff.stock, buff.seuil);
            break;
    }

    }
    fclose(file);
}

void Ajouter_Produit(FILE* file) {
    file = fopen("text.txt","a");
    printf("entrer le nombre d'elements a ajouter : ");
    int n;
    scanf("%d",&n);
    Produit* tab = (Produit*) malloc(sizeof(Produit) * n);
    for(int i = 0; i<n ; i++){
        printf("Lecture de l'article %d\n",i+1);
        printf("entrer la reference : ");
        scanf("%d",&tab[i].ref );
        printf("entrer la designation : ");
        scanf("%s",tab[i].designation );
        printf("entrer le prix unitaire : ");
        scanf("%f",&tab[i].PrixUnit );
        printf("entrer combien le stock : ");
        scanf("%d",&tab[i].stock );
        printf("entrer le seuil : ");
        scanf("%d",&tab[i].seuil );
        fprintf(file,"%d %s %.2f %d %d\n",tab[i].ref,tab[i].designation,tab[i].PrixUnit,tab[i].stock,tab[i].seuil);
    }


    free(tab);
    fclose(file);
}

void SupprimerProduit(FILE* file){
    file = fopen("text.txt","r");
    printf("entrer la reference : ");
    int ref;
    scanf("%d",&ref);
    Produit buff;
    FILE* bufferFile;
    bufferFile = fopen("buffer.txt","w");
    //recherche de lelement
    while(fscanf(file,"%d %s %f %d %d", &buff.ref, buff.designation, &buff.PrixUnit, &buff.stock, &buff.seuil) == 5){
    //
        //cas si on trouve l'element
        if (buff.ref == ref) {
            printf("%d %s %f %d %d\n", buff.ref, buff.designation, buff.PrixUnit, buff.stock, buff.seuil);
            printf("est ce que vous etes sur? Y/y N/n : ");
            char ans;
            while(getchar() != '\n');
            do scanf("%c",&ans); while (ans != 'Y' && ans != 'y' && ans != 'N' && ans != 'n' );
            //copie de donnees
            if(ans == 'Y' || ans == 'y') {    
                rewind(file);
                //on met les elements different de notre produit dans un autre fichier
                while(fscanf(file,"%d %s %f %d %d", &buff.ref, buff.designation, &buff.PrixUnit, &buff.stock, &buff.seuil) == 5){
                    if(buff.ref != ref){
                        fprintf(bufferFile,"%d %s %f %d %d\n", buff.ref, buff.designation, buff.PrixUnit, buff.stock, buff.seuil);
                    }
                }
                fclose(file);
                fclose(bufferFile);
                remove("text.txt");
                rename("buffer.txt","text.txt");
                break;

            }
            //fin copie
            else {
                printf("Arret de supression\n");
                printf("Retour au menu Principale...\n");

            }
            
    }
}
}
void Augmenter_Prix_Produit(FILE* file){
    file = fopen("text.txt","r");
    FILE* bufferFile;
    bufferFile = fopen("btext.txt","w");
    Produit buff;
    while(fscanf(file,"%d %s %f %d %d", &buff.ref, buff.designation, &buff.PrixUnit, &buff.stock, &buff.seuil) == 5){
        if(buff.PrixUnit >= 100){
            buff.PrixUnit = buff.PrixUnit + ( (float)buff.PrixUnit * 0.1);
        }
        fprintf(bufferFile,"%d %s %f %d %d\n", buff.ref, buff.designation, buff.PrixUnit, buff.stock, buff.seuil);}
    
    fclose(bufferFile);
    fclose(file);
    remove("text.txt");
    rename("btext.txt","text.txt");
    printf("prix augmenté avec succes\n");
}

void main(void){
    FILE* file;
    label :
    printf(
        "------------------------\n"
        "1 Création de fichier \n"
        "2 Afficher votre fichier \n"
        "3 Rechercher un fichier \n"
        "4 Ajouter un produit \n"
        "5 Supprimer un produit \n"
        "6 Augmenter les prix \n"
        "7 Quitter \n");
        
        int option;
        do scanf("%d",&option); while(option <0 || option > 7);
    switch (option)
    {
    case 1:
    Creer_Produit(file);
    break;

    case 2 : 
    Lister_Produit(file);
    break;

    case 3 : 
    Rechercher_Produit(file);
    break;

    case 4 : 
    Ajouter_Produit(file);
    break;

    case 5 : 
    SupprimerProduit(file);
    break;

    case 6 : 
    Augmenter_Prix_Produit(file);
    break;

    case 7:
    printf("Fermeture...");
    exit(0);
    }
   goto label;
}
