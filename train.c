#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <stdbool.h>
/*
// tri par selection, tri par insertion, tri a bulle

void tri_selection (int *tab, int taille, int i){
    if (i == taille - 1){
        return;
    }
    else{
        int min_index = i;
            for (int j = i + 1; j < taille; j++){
                if (tab[j] < tab[min_index]){
                    min_index = j;
                }
            }

            int temp = tab[i];
            tab[i] = tab[min_index];
            tab[min_index] = temp;
            tri_selection(tab, taille, i + 1);

    } 
}

void tri_insertion(int *tab, int taille, int i) {
    if (i == taille) {
        return;
    } else {
        int key = tab[i];
        int j = i - 1;

        while (j >= 0 && tab[j] > key) {
            tab[j + 1] = tab[j];  
            j--;
        }
        tab[j++] = key;
        tri_insertion(tab, taille, i + 1);
    }
}

void tri_bulle(int *tab, int taille, int i){ 
        if (i == taille - 1){
            return;
        }
        else { 
            for (int j = 0; j < taille - i - 1; j++){
                if (tab[j] > tab[j + 1]){
                    int temp = tab[j];
                    tab[j] = tab[j + 1];
                    tab[j + 1] = temp;
                }
            }
            tri_bulle(tab, taille, i + 1);
        }
}

 // tri fusion et tri rapide 

void tri_fusion (int *tab, int taille, int i) {
    if (taille < 2) {
        return;
    }

    int mid = taille / 2;
    tri_fusion(tab, mid, i);
    tri_fusion(tab + mid, taille - mid, i);

    int *temp = malloc(taille * sizeof(int));
    if (temp == NULL) {
        printf("Erreur d'allocation mémoire.\n");
        return;
    }

    int left = 0, right = mid, index = 0;

    while (left < mid && right < taille) {
        if (tab[left] <= tab[right]) {
            temp[index++] = tab[left++];
        } else {
            temp[index++] = tab[right++];
        }
    }

    while (left < mid) {
        temp[index++] = tab[left++];
    }

    while (right < taille) {
        temp[index++] = tab[right++];
    }
 
    for (int j = 0; j < taille; j++) {
        tab[j] = temp[j];
    }

    free(temp);
}

void tri_rapide(int *tab, int taille, int i) {
    if (taille < 2) {
        return;
    }

    int pivot = tab[taille - 1];
    int j = 0;

    for (int k = 0; k < taille - 1; k++) {
        if (tab[k] < pivot) {
            int temp = tab[j];
            tab[j] = tab[k];
            tab[k] = temp;
            j++;
        }
    }

    int temp = tab[j];
    tab[j] = tab[taille - 1];
    tab[taille - 1] = temp;

    tri_rapide(tab, j, i);
    tri_rapide(tab + j + 1, taille - j - 1, i);
}


int main() {
    int n;
    printf("Saisir la taille du tableau : ");
    scanf("%d", &n);

    if (n <= 0) {
        printf("Taille invalide.\n");
        return 1;
    }

    int *tab = malloc(n * sizeof(int));

    if (tab == NULL){
        printf ("erreur de segmentation \n");
        return 1;
    }
    
    else {
        srand(time(NULL));
        for (int i = 0; i < n; i++) {
            tab[i] = rand() % 100 + 1;
        }
    }

    afficher_tab (tab, n, 0);
    
    
    tri_selection(tab, n, 0);

    printf ("voici le tableau trié \n");
    afficher_tab(tab, n, 0);

    printf("voici le tableau trié avec la methode du tri a bulle \n");
    tri_bulle(tab, n, 0);
    afficher_tab(tab, n, 0);

    printf("voici le tableau trié avec la methode du tri par insertion \n");
    tri_insertion(tab, n, 1);
    afficher_tab(tab, n, 0);
     
    free(tab);
  return 0;  
}
  
 typedef struct chainof {
    int data; // Donnée de l'élément
    struct chainof *next; // Pointeur vers le prochain élément de la liste
 } chainof;

 chainof *createNode(int value) { // Fonction pour créer un nouvel élément de la liste
    chainof *newNode = (chainof *)malloc(sizeof(chainof)); // Allocation dynamique de mémoire pour le nouvel élément
    if (newNode == NULL) {
        printf("Erreur d'allocation mémoire.\n");
        exit(1);
    }
    newNode->data = value; // Initialisation de la donnée
    newNode->next = NULL; // Initialisation du pointeur vers le prochain élément à NULL
    return newNode;
 }

 void parcourirListe(chainof *head) { // Fonction pour parcourir et afficher la liste
    chainof *current = head; // Pointeur pour parcourir la liste   
    while (current != NULL) { // Tant que l'on n'a pas atteint la fin de la liste
        printf("%d -> ", current->data); // Affichage de la donnée de l'élément courant
        current = current->next; // Passage à l'élément suivant
    }   
 }   


 int addNodedebut(chainof **head, int value) { // Fonction pour ajouter un élément au début de la liste
    chainof *newNode = createNode(value); // Création du nouvel élément
    newNode->next = *head; // Le nouvel élément pointe vers l'ancien premier élément
    *head = newNode; // Le nouvel élément devient le premier élément de la liste
    return 0;
 }

int addNodeend(chainof **head, int value) {
    chainof *newNode = createNode(value);

    if (*head == NULL) {
        // Liste vide : le nouvel élément devient le premier
        *head = newNode; 
    } else {
        chainof *current = *head; // Pointeur pour parcourir la liste
        while (current->next != NULL) { // Tant que l'on n'a pas atteint le dernier élément
            current = current->next; // Passage à l'élément suivant
        }
        current->next = newNode; // Le dernier élément pointe vers le nouvel élément
    }
    return 0;
}

int addNodemiddle(chainof **head, int value, int position) {
    if (position < 0) {
        printf("Position invalide.\n");
        return -1;
    }

    if (position == 0) {
        // Insertion en tête
        addNodedebut(head, value);
        return 0;
    }

    chainof *current = *head;

    // On avance jusqu'au nœud juste avant la position souhaitée
    for (int i = 0; i < position - 1 && current != NULL; i++) {
        current = current->next; // Passage à l'élément suivant
    }

    if (current == NULL) {
        // Position trop grande : on ajoute simplement à la fin
        addNodeend(head, value);
        return 0;
    }

    // Insertion normale entre current et current->next
    chainof *newNode = createNode(value);
    newNode->next = current->next; // Le nouvel élément pointe vers l'élément suivant de current
    current->next = newNode; // L'élément current pointe vers le nouvel élément

    return 0;
}

    int removeNode(chainof **head, int value) { // Fonction pour supprimer un élément de la liste
    chainof *current = *head; // Pointeur pour parcourir la liste
    chainof *previous = NULL; // Pointeur pour garder une trace de l'élément précédent
    while (current != NULL) { // Tant que l'on n'a pas atteint la fin                       
        if (current->data == value) { // Si l'élément courant contient la valeur à supprimer
                if (previous == NULL) { // Si l'élément courant est le premier élément
                    *head = current->next; // Le deuxième élément devient le premier élément
                } else {
                    previous->next = current->next; // L'élément précédent pointe vers l'élément suivant de l'élément courant
                }
                free(current); // Libération de la mémoire de l'élément courant
                return 0;
            }
            previous = current; // Mise à jour de l'élément précédent
            current = current->next; // Passage à l'élément suivant
        }
        printf("Valeur non trouvée dans la liste.\n");
        return -1;
    }    

    int main() { 
    chainof *head = NULL; // Pointeur vers le premier élément de la liste   
    head = createNode(10); // Création du premier élément avec la valeur 10
    addNodeend(&head, 20); // Ajout d'un élément à la fin avec la valeur 20
    addNodemiddle(&head, 15, 1); // Ajout d'un élément au milieu avec la valeur 15 à la position 1
    parcourirListe(head); // Parcours et affichage de la liste
    printf("\n");
    removeNode(&head, 15); // Suppression de l'élément avec la valeur 15
    parcourirListe(head); // Parcours et affichage de la liste après suppression
    }
*/
/*
typedef struct chainof { 
    int data;
    struct chainof *next;
} chainof;

chainof *createNode  (int value) {

    chainof *newNode = (chainof *)malloc(sizeof(chainof));
    if (newNode == NULL){
        printf ("erreur d'allocation mémoire");
        exit(1);
    } else {
        newNode->data = value;
        newNode->next = NULL;
        return newNode;
    }
}

chainof *insertdebut(chainof *head, int value){

    chainof *newNode = createNode(value);
    newNode->next = head;
    return newNode;
}

chainof *inserftfin(chainof *head, int value){

    chainof *newNode = createNode(value);
    if (head == NULL){
        return newNode;
    } else {
        chainof *current = head;
        while (current->next != NULL){
            current = current->next;
        }
        current->next = newNode;
        return head;
    }
}

void afficherliste(chainof *head){

    if (head == NULL){
        printf ("la liste est vide \n");
    }else{
        chainof *courant = head;
        while (courant != NULL){
            printf ("%d -> ", courant->data);
            courant = courant->next;
        }
    }
}
/*
int puissancededeux (int n){
    if  (n == 0){
        return 1;
    } else {
        return 2*puissancededeux(n - 1);
    }
}

int main(){
    int n, value; char reponse;
    chainof *head = NULL;
    printf("saisir un entier n : ");
    scanf("%d", &n);
    value = puissancededeux(n);
    head = inserftfin(head, value);
    afficherliste(head);
    printf ("voulez vous voir la prochaine puissance de 2 ? (o/n) : ");
    scanf(" %c", &reponse);

    while (reponse == 'o' || reponse == 'O'){
        n++;
        value = puissancededeux(n);
        head = inserftfin(head, value);
        afficherliste(head);
        printf ("voulez vous voir la prochaine puissance de 2 ? (o/n) : ");
        scanf(" %c", &reponse);
    }

    return 0;
}
*/
/*
int main (){
    chainof *head = NULL; int value;

    printf ("saisir un entier : ");
    scanf ("%d", &value);

    if ( head == NULL || value < head->data){
        head = insertdebut(head, value);
    } else {
        chainof *newNode = createNode(value);
        chainof *current = head;
        while ( current ->next != NULL && value > current->next->data){
            current = current-> next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }
    
    return 0;
}
*/
/*
chainof *deleteNode (chainof *head, int value){

    if (head == NULL){
        return NULL;
    }

    if (head->data == value){
        chainof *temp = head;
        head = head->next;
        free(temp);
        return head;
    }

    chainof *current = head;
    while (current->next != NULL && current->next->data != value){ //
        current = current->next;
    }

    if (current->next != NULL){
        chainof *temp = current->next;
        current->next = current->next->next;
        free(temp);
    }

    return head;
}

chainof *searchNode (chainof *head, int parametre){

    chainof *current = head;
    while (current != NULL){
        if (current->data == parametre){
            current = deleteNode(head, parametre);
            return current;
        }
    }
    return NULL;
}


chainof *deleteAll(chainof *head, int parametre){
    // Supprimer toutes les occurrences en tête
    while (head != NULL && head->data == parametre){
        chainof *temp = head;
        head = head->next;
        free(temp);
    }

    // Parcourir le reste de la liste
    chainof *current = head;
    while (current != NULL && current->next != NULL){
        if (current->next->data == parametre){
            chainof *temp = current->next;
            current->next = current->next->next;
            free(temp);
            // on ne fait PAS current = current->next ici,
            // car current->next a changé, il faut réexaminer le nouveau current->next
        } else {
            current = current->next;
        }
    }

    return head;
}

*/

/*
int main(){

    chainof *head = NULL, *tail = NULL; int parametre;
    srand(time(NULL));

    for (int i = 0; i < 10; i++){

        int value = rand() % 6;
        head = inserftfin(head, value);
    }
    printf("la liste generé est : \n");
    afficherliste(head);
    printf ("\n");
    printf ("la liste inversé est : \n");
    
    chainof *current = head;

    while ( current != NULL){
        
        tail = insertdebut(tail, current->data);
        current = current->next;
    }
    afficherliste(tail);
    printf ("\n");

    printf("voici la liste chaine inversé sans passe par une liste intermediaire \n");

    chainof *prev = NULL;
    current = head; 
    while (current != NULL){
        chainof *nextNode = current->next;
        current->next = prev;
        prev = current;
        current = nextNode;
    }
    afficherliste(prev);
    printf ("\n");

    return 0;
}

*/
/*
#define NB_NOTES 10


typedef struct Etudiant{
    char nom[50];
    char prenom[50];
    int groupe;
    float notes [NB_NOTES];
} Etudiant; // Définition d'une structure Etudiant qui contient le nom, le prénom, le groupe et un tableau de notes

typedef struct chainof{
    Etudiant etudiant;
    struct chainof *next;
} chainof; // Définition d'une structure chainof qui contient un étudiant et un pointeur vers le prochain élément de la liste

chainof *sasirEtudiant (chainof *head){

    chainof *new = malloc(sizeof(chainof)); // Allocation dynamique de mémoire pour un nouvel élément de la liste
    if (new == NULL){
        printf("Erreur d'allocation mémoire.\n");
        exit(1);
    }
    else {
        printf ("saisir le nom de l'etudiant : ");
        scanf ("%s", new->etudiant.nom);
        printf ("saisir le prenom de l'etudiant : ");
        scanf ("%s", new->etudiant.prenom);
        printf ("saisir le groupe de l'etudiant : ");   
        scanf ("%d", &new->etudiant.groupe); 

        for (int i = 0; i < NB_NOTES; i++){
            new->etudiant.notes[i] = rand() % 21; // Génération aléatoire des notes entre 0 et 20
        }

        if (head = NULL){
            return new;
        }else{
            chainof *current = head;

            while (current->next != NULL){
                current = current->next;
            }
            current->next = new;
        }

        return head;

    }
}

void listeParGroupe (chainof *head, int groupe){
   chainof *current = head;

   while (current != NULL){

    if (current->etudiant.groupe == groupe){

        printf ("%s %s\n", current->etudiant.nom, current->etudiant.prenom);
    }

    current = current->next;
   }
    
}

float moytab( int *tab, int n){
    int somme = 0;
    for ( int i=0; i < n; i++){

        somme += tab[i];
    }
    return (float)somme / n;
}

Etudiant *trouveEtudiant(char *nom, char *prenom, chainof *head){
    chainof *current = head;
    while (current != NULL){
        if (strcmp(current->etudiant.nom, nom) == 0 &&
            strcmp(current->etudiant.prenom, prenom) == 0){
            return &(current->etudiant);
        }
        current = current->next;
    }
    return NULL;
}

float moyenneEtudiant(Etudiant *e){
    float moy = 0;
    for (int i = 0; i < NB_NOTES; i++){
        moy += e->notes[i];
    }
    return moy / NB_NOTES;
}



void moyenneSpiruline(chainof *head){
    Etudiant *e = trouveEtudiant("Barnabus", "Spiruline", head);
    if (e == NULL){
        printf("Erreur : aucun etudiant nomme Spiruline Barnabus\n");
    } else {
        printf("Moyenne de %s %s : %.2f\n", e->prenom, e->nom, moyenneEtudiant(e));
    }
}

/* 8. Moyenne de toute la promotion 
float moyennePromotion(chainof *head){
    float sommeTotale = 0;
    int nbEtudiants = 0;

    chainof *current = head;
    while (current != NULL){
        sommeTotale += moyenneEtudiant(&current->etudiant);
        nbEtudiants++;
        current = current->next;
    }

    return nbEtudiants == 0 ? 0 : sommeTotale / nbEtudiants;
}

/* 9. Etudiant avec la plus mauvaise moyenne 
void afficherPireMoyenne(chainof *head){
    if (head == NULL) return;

    chainof *current = head;
    chainof *pire = head;
    float pireMoy = moyenneEtudiant(&head->etudiant);

    while (current != NULL){
        float moy = moyenneEtudiant(&current->etudiant);
        if (moy < pireMoy){
            pireMoy = moy;
            pire = current;
        }
        current = current->next;
    }

    printf("Plus mauvaise moyenne : %s %s (%.2f)\n",
           pire->etudiant.prenom, pire->etudiant.nom, pireMoy);
}

/* Programme principal de demonstration *
int main(){
    chainof *head = NULL;
    int nbEtudiants;

    srand(time(NULL));

    printf("Combien d'etudiants voulez-vous saisir ? ");
    scanf("%d", &nbEtudiants);

    for (int i = 0; i < nbEtudiants; i++){
        head = sasirEtudiant(head);
    }

    printf("\n--- Etudiants du groupe 1 ---\n");
    listeParGroupe(head, 1);

    moyenneSpiruline(head);

    printf("\nMoyenne de la promotion : %.2f\n", moyennePromotion(head));

    afficherPireMoyenne(head);

    return 0;
}
*/
/*
typedef struct PileDynamique {
    int data;
    struct PileDynamique *next;
} PileDynamique;

typedef struct chainof {
    int data;
    struct chainof *next;
} chainof;

typedef struct pilestatique{
    int size;
    chainof *top; // Pointeur vers le sommet de la pile
} pilestatique;


PileDynamique *createNode(int value) { 
    PileDynamique *newNode = (PileDynamique *)malloc(sizeof(PileDynamique));
    if (newNode == NULL) {
        printf("Erreur d'allocation mémoire.\n");
        exit(1);
    }
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

PileDynamique *inserstart(PileDynamique *head, int value) {
    PileDynamique *newNode = createNode(value);
    if (newNode == NULL) {
        printf("Erreur d'allocation mémoire.\n");
        exit(1);
    }
    newNode->next = head; // Le nouvel élément pointe vers l'ancien sommet
    head = newNode; // Le nouvel élément devient le sommet de la pile
    return  head;
}

void afficherPile(PileDynamique *head) {
    PileDynamique *current = head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");// Fin de la pile
}

PileDynamique *depiler(PileDynamique *head) {
    if (head == NULL) {
        printf("La pile est vide.\n");
        return NULL;
    }
    PileDynamique *temp = head;
    head = head->next;
    free(temp);
    return head;
}


pilestatique *createStack() { 
    pilestatique *stack = (pilestatique *)malloc(sizeof(pilestatique));//
    if (stack == NULL) {
        printf("Erreur d'allocation mémoire.\n");
        exit(1);
    }
    stack->size = 0; // Initialisation de la taille de la pile à 0
    stack->top = NULL; // Initialisation du sommet de la pile à NULL
}

pilestatique *empiler(pilestatique *stack, int value) {
    chainof *newNode = (chainof *)malloc(sizeof(chainof)); // Allocation dynamique de mémoire pour le nouvel élément
    if (newNode == NULL) {
        printf("Erreur d'allocation mémoire.\n");
        exit(1);
    }
    newNode->data = value;
    newNode->next = stack->top; // Le nouvel élément pointe vers l'ancien sommet
    stack->top = newNode; // Le nouvel élément devient le sommet de la pile
    stack->size++; // Incrémentation de la taille de la pile
    return stack;
}

pilestatique *depilerStatique(pilestatique *stack) {
    if (stack->top == NULL) { // Vérification si la pile est vide
        printf("La pile est vide.\n");
        return stack;
    }
    chainof *temp = stack->top;
    stack->top = stack->top->next; // Le sommet devient l'élément suivant
    free(temp); // Libération de la mémoire de l'ancien sommet
    stack->size--; // Décrémentation de la taille de la pile
    return stack;
}

pilestatique *afficherPileStatique(pilestatique *stack) {
    chainof *current = stack->top;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
    return stack;
}


typedef struct fileDynamique {
    int data;
    struct fileDynamique *next;
} fileDynamique;

fileDynamique *createNodeFile(int value) {
    fileDynamique *newNode = (fileDynamique *)malloc(sizeof(fileDynamique));
    if (newNode == NULL) {
        printf("Erreur d'allocation mémoire.\n");
        exit(1);
    }
    newNode->data = value;
    newNode->next = NULL;
    return newNode;
}

fileDynamique *enfiler(fileDynamique *head, int value) {
    fileDynamique *newNode = createNodeFile(value);
    if (head == NULL) {
        return newNode;
    } else {
        fileDynamique *current = head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
        return head;
    }
}

fileDynamique *defiler(fileDynamique *head) {
    if (head == NULL) {
        printf("La file est vide.\n");
        return NULL;
    }
    fileDynamique *temp = head;
    head = head->next;
    free(temp);
    return head;
}

fileDynamique *afficherFile(fileDynamique *head) {
    fileDynamique *current = head;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
    return head;
}

typedef struct fileStatique {
    int size;
    chainof *front; // Pointeur vers le premier élément de la file
    chainof *rear;  // Pointeur vers le dernier élément de la file
} fileStatique;

fileStatique *createQueue() {
    fileStatique *queue = (fileStatique *)malloc(sizeof(fileStatique));
    if (queue == NULL) {
        printf("Erreur d'allocation mémoire.\n");
        exit(1);
    }
    queue->size = 0; // Initialisation de la taille de la file à 0
    queue->front = NULL; // Initialisation du premier élément de la file à NULL
    queue->rear = NULL;  // Initialisation du dernier élément de la file à NULL
    return queue;
}

fileStatique *enfilerStatique(fileStatique *queue, int value) {
    chainof *newNode = (chainof *)malloc(sizeof(chainof));
    if (newNode == NULL) {
        printf("Erreur d'allocation mémoire.\n");
        exit(1);
    }
    newNode->data = value;
    newNode->next = NULL;

    if (queue->front == NULL) {
        // La file est vide : le nouvel élément devient le premier et le dernier
        queue->front = newNode;
        queue->rear = newNode;
    } else {
        // Ajout à la fin de la file
        queue->rear->next = newNode; // Le dernier élément actuel pointe vers le nouvel élément
        queue->rear = newNode;
    }
    queue->size++; // Incrémentation de la taille de la file
    return queue;
}

fileStatique *defilerStatique(fileStatique *queue) {
    if (queue->front == NULL) {
        printf("La file est vide.\n");
        return queue;
    }
    chainof *temp = queue->front;
    queue->front = queue->front->next; // Le premier élément devient l'élément suivant
    free(temp); // Libération de la mémoire de l'ancien premier élément
    queue->size--; // Décrémentation de la taille de la file

    if (queue->front == NULL) {
        // Si la file est maintenant vide, on met le dernier élément à NULL
        queue->rear = NULL;
    }
    return queue;
}

fileStatique *afficherFileStatique(fileStatique *queue) {
    chainof *current = queue->front;
    while (current != NULL) {
        printf("%d -> ", current->data);
        current = current->next;
    }
    printf("NULL\n");
    return queue;
}










int main() {
    PileDynamique *head = NULL;
    int n, value;

    printf("Combien d'entiers voulez-vous empiler ? ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Saisir un entier : ");
        scanf("%d", &value);
        head = inserstart(head, value);
    }

    printf("Contenu de la pile :\n");
    afficherPile(head);

    printf("Depilage des elements :\n");
    while (head != NULL) {
        head = depiler(head);
        afficherPile(head);
    }

    return 0;
}

*/
/*
typedef struct Musique{

     char titre[50];
     char artiste[50];
     int temps;
     int fav;
}Musique;

typedef struct playlistdynamique {
    Musique musique;
    struct playlistdynamique *next;
}playlistdynamique;

playlistdynamique *dureeplaylist (playlistdynamique *head){
    playlistdynamique *current = head;
    int Totaltemps = 0;
    while (current != NULL){
        Totaltemps += current->musique.temps;
        current = current->next;
    }
    printf("La durée totale de la playlist est : %d secondes\n", Totaltemps);
    return head; //
}

playlistdynamique *ajoutermusique (playlistdynamique *head, Musique musique){ 
    playlistdynamique *newNode = malloc(sizeof(playlistdynamique));
    if (newNode == NULL){
        printf("Erreur d'allocation mémoire.\n");
        exit(1);
    }
    newNode->musique = musique;
    newNode->next = NULL;

    if (head == NULL){
        return newNode;
    } else {
        playlistdynamique *current = head;
        while (current->next != NULL){
            current = current->next;
        }
        current->next = newNode;
        return head;
    }
}

playlistdynamique *jouermusique(playlistdynamique *head){
    if (head == NULL){
        printf("La playlist est vide.\n");
        return head;
    }else {
        playlistdynamique *temp = head;
        printf ("Lecture de la musique : %s par %s en %d secondes\n", temp->musique.titre, temp->musique.artiste, temp->musique.temps); 
        head = head->next;
        free(temp);
    }
    return head;
}

playlistdynamique *aleatoire(playlistdynamique *head){

     playlistdynamique *nouvelle = NULL;  

    while (head != NULL) {
        playlistdynamique *m = head;
        head = head->next;
        m->next = NULL;
        // 2. On l'ajoute au hasard au début ou à la fin de la nouvelle liste
        if (nouvelle == NULL) {              // première musique
            nouvelle = m;
        } else if (rand() % 2 == 0) {        // ajout au début
            m->next = nouvelle;
            nouvelle = m;
        } else {                             // ajout à la fin : on parcourt
            playlistdynamique *current = nouvelle;
            while (current->next != NULL) {
                current = current->next;
            }
            current->next = m;
        }
    }

    // 3. La playlist mélangée contient toutes les musiques
    return nouvelle;
}

playlistdynamique *changeposition(playlistdynamique *head, Musique musique){
    playlistdynamique *current = head;

while (current != NULL && (strcmp(current->musique.titre, musique.titre) != 0)) {
        current = current->next;
    } // On cherche la musique dans la playlist

    if (current == NULL) {
        printf("Musique introuvable.\n");
        return head;
    }

    if (current->next == NULL) {
        printf("La musique est déjà la dernière, impossible de la décaler.\n");
        return head;
    }

    // On échange avec la musique suivante
    Musique tmp = current->musique;
    current->musique = current->next->musique;
    current->next->musique = tmp;

    return head;   // head ne change pas
}

playlistdynamique *favoris( playlistdynamique *head){
    playlistdynamique *current = head;
    playlistdynamique *favList = NULL;

    while (current != NULL) {
        if (current->musique.fav) {
            favList = ajoutermusique(favList, current->musique);
        }
        current = current->next;
    }

    return favList;
}
*/
/*
#define  HAUTEUR 6

typedef struct piledyn{
    
    int poids; // Poids du conteneur
    struct piledyn *next; // Pointeur vers le conteneur suivant dans la pile

}piledyn;

typedef struct navire{
    
    piledyn **cases; // Tableau de piles de conteneurs
    int N; // Nombre de conteneurs empilés
} navire; // Définition d'une structure navire qui contient un tableau de piles de conteneurs et le nombre de conteneurs empilés


piledyn *empiler(piledyn *head, int poids) {
}

int compterpiles(piledyn *head) {
}

piledyn *depiler(piledyn *head, int *poids) {

    if (head == NULL) {
        printf("La pile est vide.\n");
        return NULL;
    }

    else {
        piledyn *temp = head;
        *poids = temp->poids;
        head = head->next;
        free(temp);
    }
    return head;
}

bool charger(navire *head, int poids) {
    for (int i = 0; i < head->N; i++) {
        piledyn *pile = head->cases[i];
        if (compterpiles(pile) < HAUTEUR && (pile == NULL || poids < pile->poids)) {
            head->cases[i] = empiler(pile, poids);
            return true;
        }
    }
    return false;
}

bool decharger(navire *head, int *poids) {
    for (int i = 0; i < head->N; i++) {
        if (head->cases[i] != NULL) {
            head->cases[i] = depiler(head->cases[i], poids);
            return true;
        }
    }
    return false;
}

int main(void) {
    navire monNavire;
    srand((unsigned) time(NULL)); // Initialisation de la graine pour la génération de nombres aléatoires

    do {
        printf("Nombre de cases du navire (entre 4 et 9) : ");
        scanf("%d", &monNavire.N);
    } while (monNavire.N <= 3 || monNavire.N > 9);   /* intervalle (3, 9] 

    monNavire.cases = malloc(monNavire.N * sizeof(piledyn *));
    if (monNavire.cases == NULL){ return 1;{
    for (int i = 0; i < monNavire.N; i++)
        monNavire.cases[i] = NULL;

    for (int k = 0; k < 10; k++)
        int poids = rand() % 81 + 10;   /* entre 10 et 90  
        if (!charger(&monNavire, poids)){ // Si le conteneur n'a pas pu être chargé
            printf("Le conteneur de poids %d n'a pas pu etre charge dans le navire.\n", poids);
        
    
    return 0;
}
*/
/*
typedef struct chainof {
    float data;
    struct chainof *next;
} chainof;
*//*
typedef struct File {
    struct chainof *head;   /* premier élément (à défiler) */
  //  struct chainof *queue;  /* dernier élément (à enfiler) */
// } File;
/*
File *createQueue() {
    File *f = malloc(sizeof(File));
    if (f == NULL) {
        printf("Erreur d'allocation mémoire.\n");
        exit(1);
    }
    f->head = NULL;
    f->queue = NULL;
    f->size = 0;
    return f;
}

int *enfiler(File *f, float valeur) {
    chainof *nouveau = malloc(sizeof(chainof));
    if (nouveau == NULL) {
        printf("Erreur d'allocation mémoire.\n");
        exit(1);
    }
    nouveau->data = valeur;
    nouveau->next = NULL;

    if (f->queue == NULL) {
        f->head = nouveau;
    } else {
        f->queue->next = nouveau;
    }

    f->queue = nouveau;
    return 1;
}

int *defiler(File *f, float *valeur) {
    if (f->head == NULL) {
        printf("La file est vide.\n");
        return f;
    }
    chainof *temp = f->head;
    *valeur = temp->data;
    f->head = f->head->next;
    if (f->head == NULL) {
        f->queue = NULL;
    }
    free(temp);
    return 1;
}

#define NB_RANGEES 8
#define NB_SIEGES  4

typedef struct chainof {
    int nbr; //nombre de personne dans un groupe
    struct chainof *next;
} chainof;

typedef struct File {
    struct chainof *head;   /* premier élément (à défiler) */
    

/*
File *entrerfile(File *f) {
    chainof *grp = malloc(sizeof(chainof));
    if (grp == NULL) {
        printf("Erreur d'allocation mémoire.\n");
        exit(1);
    }
    grp->nbr = rand() % 9 + 2;
    grp->next = NULL;

    if (f->queue == NULL) {
        f->head = grp;
    } else {
        f->queue->next = grp;
    }

    f->queue = grp;
    return f;
}

File *sortirfile(File *f, int *groupe) {
    if (f == NULL || f->head == NULL) {
        printf("La file est vide.\n");
        *groupe = 0;
        return f;
    }
    chainof *temp = f->head;
    *groupe = temp->nbr;
    f->head = f->head->next;
    if (f->head == NULL) {
        f->queue = NULL;
    }
    free(temp);
    return f;
}

int filePleine(File *f){
    int count = 0;
    chainof *current = f->head;
    while (current != NULL) {
        count = count + current->nbr;
        current = current->next;
    }
    if (count >= 500) {
        return 1; // La file est pleine
    }
    return 0; // La file n'est pas pleine
}

/* nombre de rangées nécessaires pour un groupe */
/*
int rangeesNecessaires(int nb) {
    if (nb <= 4) return 1;
    if (nb <= 8) return 2;
    return 3;
}

File *remplirTrain(File *f) {
    int rangeesLibres = NB_RANGEES;
    int placesOccupees = 0;     /* personnes réellement assises */
    /*
    int groupe;

    while (f->head != NULL) {
        int besoin = rangeesNecessaires(f->head->nbr);

        if (besoin > rangeesLibres)
            break;              /* le groupe ne rentre pas : le train part */
/*
        f = sortirFile(f, &groupe);   /* le groupe embarque *//*
        placesOccupees += groupe;
    }

    printf("Places vides dans le train : %d\n",
           NB_RANGEES * NB_SIEGES - placesOccupees);
    return f;
}
/*
File *three_minutes(File *f) {
    /* 16 groupes tentent d'entrer dans la file *//*
    for (int i = 0; i < 16; i++) { // 16 groupes
        if (!filePleine(f))
            entrerFile(f);
        /* sinon le bâtiment est plein : le groupe n'entre pas */
    

    /* 2 trains sont remplis et partent 
    for (int t = 0; t < 2; t++)
        f = remplirTrain(f);

    return f;
}
*/
/*
typedef struct chainof{

    ptree node;
    struct chainof *next;
}chainof;

typedef struct file{

    struct chainof *head;
    struct chainof *queu; 
}file;

typedef struct tree{
    int data;
    struct tree *left;
    struct tree *right;
} tree;

typedef tree *ptree; // Définition d'un pointeur vers un arbre binaire

void enfiler(file *f, ptree n) {
    if (n == NULL) return; // Ne pas enfiler les nœuds NULL
    
    chainof *nouveau = (chainof*)malloc(sizeof(chainof));
    if (nouveau == NULL) {
        printf("Erreur d'allocation maillon.\n");
        exit(1);
    }
    nouveau->node = n;
    nouveau->next = NULL;

    if (fileEstVide(f)) {
        f->head = nouveau;
        f->queu = nouveau;
    } else {
        f->queu->next = nouveau;
        f->queu = nouveau;
    }
}

ptree defiler(file *f) {
    if (fileEstVide(f)) return NULL;

    chainof *temp = f->head;
    ptree n = temp->node;
    f->head = f->head->next;

    if (f->head == NULL) {
        f->queu = NULL;
    }

    free(temp);
    return n;
}

int fileEstVide(file *f) {
    return (f == NULL || f->head == NULL);
}

void libererFile(file *f) {
    while (!fileEstVide(f)) {
        defiler(f);
    }
    free(f);
}

ptree createNode(int value) {
    ptree newNode = (ptree)malloc(sizeof(tree));
    if (newNode == NULL) {
        printf("Erreur d'allocation mémoire.\n");
        exit(1);
    }
    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}


int  estvide(ptree node) {
    if (node == NULL) {
        return 1; // L'arbre est vide
    } else {
        return 0; // L'arbre n'est pas vide
    }
}

int estfeuille(ptree node) {
    if (node == NULL) {
        return 0; // Un nœud NULL n'est pas une feuille
    }
    if (node->left == NULL && node->right == NULL) {
        return 1; // Le nœud est une feuille
    } else {
        return 0; // Le nœud n'est pas une feuille
    }
}

int element (ptree node ) {
    if (node == NULL) {
        printf("Erreur : le nœud est NULL.\n");
        exit(1);
    }
    return node->data; // Retourne la valeur du nœud
}

int existesunleft(ptree node) {
    return node != NULL && node->left != NULL;
}

int existesunright(ptree node) {
    return node != NULL && node->right != NULL;
}

ptree insertLeft(ptree node, int value) {
    if (node == NULL) {
        printf("Erreur : le nœud est NULL.\n");
        exit(1);
    }
    ptree newNode = createNode(value);
    node->left = newNode; // Insère le nouveau nœud à gauche
    return newNode;
}

ptree insertRight(ptree node, int value) {
    if (node == NULL) {
        printf("Erreur : le nœud est NULL.\n");
        exit(1);
    }
    ptree newNode = createNode(value);
    node->right = newNode; // Insère le nouveau nœud à droite
    return newNode;
}

void prefixe(ptree node) {
    if (node == NULL) return;
    printf("%d ", node->data);   
    prefixe(node->left); // 
    prefixe(node->right); 
}
void postfixe(ptree node) {
    if (node == NULL) return;       
    postfixe(node->left);           
    postfixe(node->right);          
    printf("%d ", node->data);      
}
void infixe(ptree node){
    
    if (node == NULL) return;      
    infixe(node->left);            
    printf("%d ", node->data);      
    infixe(node->right);            

void parcoursLargeur(ptree root) {
    if (root == NULL) return;

    file *f = creerFile();
    enfiler(f, root);

    while (!fileEstVide(f)) {
        ptree courant = defiler(f); 
        
        // Traitement du nœud courant
        printf("%d ", courant->data);

        // Enfilage des fils gauche et droit
        if (courant->left != NULL) {
            enfiler(f, courant->left);
        }
        if (courant->right != NULL) {
            enfiler(f, courant->right);
        }
    }

    libererFile(f);
}

int main(void) {
    ptree root = createNode(1);

    insertLeft(root, 2);
    insertLeft(root->left, 3);
    insertLeft(root->left->left, 4);
    insertRight(root->left, 6);          
    insertRight(root->left->left, 5);
    insertRight(root->left->right, 7);
    insertRight(root, 8);
    insertLeft(root->right, 9);
    insertRight(root->right, 10);

    printf("Prefixe  : "); prefixe(root);  printf("\n");
    printf("Postfixe  : "); postfixe(root);  printf("\n");

    return 0;
}
*/


typedef struct AVLtree {
    int data;
    struct AVLtree *left;
    struct AVLtree *right;
    int height;
} AVLtree;

AVLtree *createAVLNode(int value) {
    AVLtree *newNode = (AVLtree *)malloc(sizeof(AVLtree));
    if (newNode == NULL) {
        printf("Erreur d'allocation mémoire.\n");
        exit(1);
    }
    newNode->data = value;
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->height = 1; // Hauteur initiale pour un nouveau nœud
    return newNode;
}



int height(AVLtree *node) {
    if (node == NULL)
        return 0;
    return node->height;
}


int max(int a, int b) {
    return (a > b) ? a : b;
}




 AVLtree *rotateleft(AVLtree *a) {
    AVLtree *b = a->right;
    AVLtree *T2 = b->left;

    // Effectuer la rotation
    b->left = a;
    a->right = T2;

    a->height = max(height(a->left), height(a->right)) + 1;
    b->height = max(height(b->left), height(b->right)) + 1; 
    return b; // Retourner le nouveau sommet

 }


AVLtree *rotateright(AVLtree *b) {
    AVLtree *a = b->left;
    AVLtree *T2 = a->right;

    // Effectuer la rotation
    a->right = b;
    b->left = T2;


    a->height = max(height(a->left), height(a->right)) + 1;
    b->height = max(height(b->left), height(b->right)) + 1; 
    return a; // Retourner le nouveau sommet
}

AVLtree *doubleRotateLeft(AVLtree *node) {
    node->right = rotateright(node->right);
    return rotateleft(node);
}

AVLtree *doubleRotateRight(AVLtree *node) {
    node->left = rotateleft(node->left);
    return rotateright(node);
}

AVLtree *equilibrer(AVLtree *node) {
    int balance = height(node->left) - height(node->right);

    // Cas gauche-gauche
    if (balance > 1 && height(node->left->left) >= height(node->left->right))
        return rotateright(node);

    // Cas gauche-droit
    if (balance > 1 && height(node->left->left) < height(node->left->right))
        return doubleRotateRight(node);

    // Cas droit-droit
    if (balance < -1 && height(node->right->right) >= height(node->right->left))
        return rotateleft(node);

    // Cas droit-gauche
    if (balance < -1 && height(node->right->right) < height(node->right->left))
        return doubleRotateLeft(node);

    return node; // Aucun déséquilibre, retourner le nœud tel quel
}

AVLtree *insertAVL(AVLtree *node, int value) {
    if (node == NULL)
        return createAVLNode(value);

    if (value < node->data)
        node->left = insertAVL(node->left, value);
    else if (value > node->data)
        node->right = insertAVL(node->right, value);
    else
        return node; // Les valeurs dupliquées ne sont pas autorisées

    node->height = 1 + max(height(node->left), height(node->right));

    return equilibrer(node);
}


AVLtree *minValueNode(AVLtree *node) {
    AVLtree *current = node;

    // Boucle vers le nœud le plus à gauche
    while (current->left != NULL)
        current = current->left;

    return current;
}


AVLtree *deleteAVL(AVLtree *root, int value) {
    if (root == NULL)
        return root;

    if (value < root->data)
        root->left = deleteAVL(root->left, value);
    else if (value > root->data)
        root->right = deleteAVL(root->right, value);
    else {
        // Cas avec un seul enfant ou aucun enfant
        if ((root->left == NULL) || (root->right == NULL)) {
            AVLtree *temp = root->left ? root->left : root->right;

            // Aucun enfant
            if (temp == NULL) {
                temp = root;
                root = NULL;
            } else { // Un seul enfant
                *root = *temp; // Copie le contenu de l'enfant non nul
            }
            free(temp);
        } else {
            // Cas avec deux enfants : obtenir le successeur en ordre
            AVLtree *temp = minValueNode(root->right);

            // Copier la valeur du successeur en ordre dans ce nœud
            root->data = temp->data;

            // Supprimer le successeur en ordre
            root->right = deleteAVL(root->right, temp->data);
        }
    }


    // Mettre à jour la hauteur du nœud courant
    root->height = 1 + max(height(root->left), height(root->right));

    // Équilibrer le nœud courant
    return equilibrer(root);
}


int main () {
    AVLtree *root = NULL;

    // Insertion de valeurs dans l'arbre AVL
    int valuesToInsert[] = {30, 20, 40, 10, 25, 35, 50};
    for (int i = 0; i < sizeof(valuesToInsert)/sizeof(valuesToInsert[0]); i++) {
        root = insertAVL(root, valuesToInsert[i]);
    }

    // Suppression d'une valeur
    root = deleteAVL(root, 20);

    // Affichage de l'arbre après les opérations
    printf("Arbre AVL après insertion et suppression :\n");
    // Vous pouvez ajouter une fonction d'affichage pour visualiser l'arbre

    return 0;
}