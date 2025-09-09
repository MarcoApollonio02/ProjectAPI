/*
Code written by Apollonio Marco for the project of Algoritmi e Principi dell'Informatica
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//CONSTANT AND COMMON RETURN VALUES OR REFERENCE VALUE

#define CHILDREN 2 //constant used to define dimension of RBtree node children
#define MAX_SIZE 512 //maximum size of a max heap 


#define FAILURE -1
#define SUCCESS 1

#define DIMENSION_RECENTLY_USED 10 //dimension used for an array of recent used node 

#define MAX_DIM_STRING 5700 //maximum dimension of string read in input. NB it's an approximation it should be around 5675
#define DIM_TOKEN 20 //maximum dimension of a substring of the input
#define DELIMETER ' ' //delimeter to create the tokens of the input string

//enumeration used to define the color of the RaBtree
enum nodeColor
{
    RED,
    BLACK
};

//enumeration used to define the Left and Right child of a RaBnode
enum Child
{
    LEFT,
    RIGHT
};

//Struct of max heap
typedef struct maxHeap{
    int size;
    int allocated_size;
    int *array;
}maxHeap;

//Struct of a Red And Black Node
typedef struct StationNode
{
    int distance;                // In this case it will be the distance of the station from zero
    int maxForward, maxBackward; // maximum station can be traveled to in both direction
    short color;
    maxHeap *h;
    struct StationNode *children[CHILDREN], *father; // children[0] = left, children[1] = right
} StationNode;


//DEFINITION OF GLOBAL VARIABLES
StationNode *root = NULL; // root of Red And Black Tree
StationNode *NIL = NULL;  // Sentinel Node, Always BLACK, initialized in main
StationNode *recentUsage[DIMENSION_RECENTLY_USED]; //small buffer with the latest used node
int recentIndex = 0;

char s[MAX_DIM_STRING]; //string read in input
char token[DIM_TOKEN]; //token generated from the input string
int tokenIndex =0; //index used to know where the next token start when getToken fuction get called


//////////////////////////////////////////////////////////////////////////////////
//GLOBAL VARIABLES FUNCTIONS
//////////////////////////////////////////////////////////////////////////////////

//update the index of the recentUsage array
void updateIndex(){
    recentIndex = (recentIndex+1)%DIMENSION_RECENTLY_USED;
}

//fuction that scan RecentUsage array and return the index of the array if founded, FAILURE if not
int scanRecentUsage(int value){
    int i;
    for (i=0; i < DIMENSION_RECENTLY_USED; i++)
    {
        if(recentUsage[i]!=NULL && recentUsage[i]->distance==value){
            return i;
        }
    }
    return FAILURE;

}

//function that generate the token (substring)
int getToken(){
    int len = strlen(s);
    int i;
    for(i=0; tokenIndex<len ; i++,tokenIndex++){
        if(s[tokenIndex]== DELIMETER){
            token[i]='\0';
            tokenIndex++;
            break;
        }
        else
            token[i]=s[tokenIndex];
    }
    if(tokenIndex>=len){
        token[i]='\0';
        return 0;
    }
    else
        return 1;
}

//////////////////////////////////////////////////////////////////////////////////
//MAX HEAP FUNCTIONS
//////////////////////////////////////////////////////////////////////////////////


// returns the index of the father node
int father(int i)
{
    return (i - 1) / 2;
}

// return the index of the left child
int left_child(int i)
{
    return 2 * i + 1;
}

// return the index of the right child
int right_child(int i)
{
    return 2 * i + 2;
}

//function used to change position between to value
void change(int *x, int *y)
{
    int temp = *x;
    *x = *y;
    *y = temp;
}

//executing the insertion of a data in the correct position
int insertMH(maxHeap* h, int node){

    //case in which the max heap was created but there were no cars
    if (h->allocated_size==0){
        h->allocated_size=MAX_SIZE/2;
        h->array=(int*) realloc(h->array, sizeof(int)*(MAX_SIZE/2));
    }

    //cases in which the size of the max heap has reached the value allocated in memory
    else if(h->size>=h->allocated_size){
        //can't allocate more than MAX_SIZE
        if(h->allocated_size>= MAX_SIZE){
        return FAILURE;
        }
        //reallocate half of MAX_SIZE
        else if(h->allocated_size<(MAX_SIZE/2)){
            h->allocated_size=MAX_SIZE/2;
            h->array=(int*) realloc(h->array,sizeof(int)*(MAX_SIZE/2));
        }
        //reallocate MAX_SIZE
        else if(h->allocated_size>=(MAX_SIZE/2) && h->allocated_size<MAX_SIZE){
            h->allocated_size=MAX_SIZE;
            h->array=(int*) realloc(h->array, sizeof(int)*(MAX_SIZE));
        }
    }

    //put at the last position of the size of the heap
    h->array[h->size] = node;
    h->size+=1;

    //makes changes to keep the property of the max heap
    int i = h->size-1;
    while ((i!=0 && h->array[father(i)]<h->array[i])){
        change(&(h->array[father(i)]),&(h->array[i]));
        i = father(i);
    }
    return SUCCESS;
}

//adjust the array to respect the property of the max heap
void heapify(maxHeap* h,int i){

    int left = left_child(i);

    int right = right_child(i);

    int largest = i;

    // check if the left node is larger than the current node
    if (left <= h->size && h->array[left] > h->array[largest])
        largest = left;
    

    // check if the right node is larger than the current node
    if (right <= h->size && h->array[right] > h->array[largest])
        largest = right;

    if (largest != i)
    {
        int temp = h->array[i];
        h->array[i] = h->array[largest];
        h->array[largest] = temp;
        heapify(h, largest);
    }
}

// converts an array into a heap
//never called CONTROL IF YOU CAN DELETE IT
void build_max_heap(maxHeap* h)
{
    int i;
    for (i = h->size / 2; i >= 0; i--)
        heapify(h, i);
}

// returns the  maximum item of the heap
//never called IT CAN BE USEFUL
int get_max(maxHeap* h)
{
    return h->array[0];
}

//never called CONTROL IF YOU CAN DELETE IT
int extract_max(maxHeap* h)
{
    int max_item = h->array[0];

    // replace the first item with the last item
    h->array[0] = h->array[h->size - 1];
    h->size -= 1;

    // maintain the heap property by heapifying the
    // first item
    heapify(h, 0);
    return max_item;
}

//never called CAN BE DELETED WHEN YOU FINISH
void print_heap(maxHeap* h)
{
    int i;
    for (i = 0; i < h->size; i++)
    {
        printf("%d - ", h->array[i]);
    }
    printf("\n");
}

// function that delete a node of the max Heap. Return value needed to see if it succeded or if it failed
int deleteMH(maxHeap* h, int node) 
{
    int i = 0;
    for (i = 0; i < h->size; i++)
    {
        if (node == h->array[i])
            break;
    }
    if(i<h->size){
        h->array[i]=-1;
        change(&(h->array[i]),&(h->array[h->size-1]));
        h->size -= 1;                         

        for (int i = h->size / 2 - 1; i >= 0; i--)
        {
            heapify(h, i);
        }
        return SUCCESS;
    }
    return FAILURE;
}

//function used to initialize a MaxHeap, create a node. and then allocate inside it a dynamic array to implement the max heap
//if dimension is 0 doesn't allocate memory
maxHeap* initializeMaxHeap(int dimension){
    maxHeap* h = malloc(sizeof(maxHeap));
    h->size=0;
    if(dimension == 0){
        h->allocated_size=0;
        h->array=NULL;
    }
    else{
        h->allocated_size=dimension;
        h->array=malloc(sizeof(int)*dimension);
    }

    for (int i = 0; i < dimension; i++)
        h->array[i]=-1;
    
    return h;
}


//////////////////////////////////////////////////////////////////////////////////
//RED AND BLACK TREE FUNCTIONS
//////////////////////////////////////////////////////////////////////////////////


//creation of a node
StationNode* createStationNode(int dist)
{
    StationNode *newnode;
    newnode = (StationNode *)malloc(sizeof(StationNode));
    newnode->distance = dist;
    newnode->color = RED;
    newnode->h=NULL;
    newnode->children[0] = NIL;
    newnode->children[1] = NIL;
    newnode->father = NIL;

    return newnode;
}

//function that execute the search of a node by it's value,
//it return the node, if it's not present it return a pointer to NIL
StationNode* treeSearch(StationNode* u, int value){
    if(u == NIL || value == u->distance){
        return u;
    }
    if(value< u->distance){
        return treeSearch(u->children[LEFT], value);
    }
    else return treeSearch(u->children[RIGHT], value);
}

//function that execute the search of the minimum value preset in a Binary Tree,
//function valid of Red And Black Tree
StationNode* treeMinimum(StationNode* x){
    while (x->children[LEFT]!= NIL){
        x=x->children[LEFT];
    }
    return x;
}

//function that execute the search of the maximum value preset in a Binary Tree,
// function valid of Red And Black Tree
StationNode* treeMaximum(StationNode* x){
    while (x->children[RIGHT]!= NIL){
        x=x->children[RIGHT];
    }
    return x;
}

//function that execute the search of the successor of a node in a Binary Tree,
// function valid of Red And Black Tree
StationNode* treeSuccessor(StationNode* x){
    if (x->children[RIGHT]!=NIL){
        return treeMinimum(x->children[RIGHT]);
    }
    StationNode* y = x->father;
    while(y != NIL && x == y->children[RIGHT]){
        x=y;
        y=y->father;
    }
    return y;
}

//function that execute the deletion of a RBnode and it's element. NB: NODE PASSED AS A PARAMETER
void deallocate(StationNode *z){
    if(z->h!=NULL){
        if(z->h->array!=NULL){
            free(z->h->array);
        }
        free(z->h);
    }
    z->father=NULL;
    z->children[LEFT]=NULL;
    z->children[RIGHT]=NULL;
    free(z);
}

//function that execute the search of the predecessor of a node in a Binary Tree,
//function valid of Red And Black Tree
StationNode* treePredecessor(StationNode* x){
    if (x->children[LEFT]!=NIL){
        return treeMaximum(x->children[LEFT]);
    }
    StationNode* y = x->father;
    while(y != NIL && x == y->children[LEFT]){
        x=y;
        y=y->father;
    }
    return y;
}

//function that execute the in-order tree walk
//project usage: probably 0 but leave it here
void inOrderWalk(StationNode* x){
    if(x != NIL){
        inOrderWalk(x->children[LEFT]);
        printf("%d ",x->distance);
        inOrderWalk(x->children[RIGHT]);
    }
}

// Function that execute the left rotate
void leftRotate(StationNode *x)
{
    StationNode *y = x->children[RIGHT];

    x->children[RIGHT] = y->children[LEFT];

    if (y->children[LEFT] != NIL)
        y->children[LEFT]->father = x;

    y->father = x->father;

    if (x->father == NIL)
        root = y;

    else if (x == x->father->children[LEFT])
        x->father->children[LEFT] = y;
    else
        x->father->children[RIGHT] = y;

    y->children[LEFT] = x;
    x->father = y;
}

// Function that execute the right rotate
void rightRotate(StationNode *x)
{
    StationNode *y = x->children[LEFT];

    x->children[LEFT] = y->children[RIGHT];

    if (y->children[RIGHT] != NIL)
        y->children[RIGHT]->father = x;

    y->father = x->father;

    if (x->father == NIL)
        root = y;

    else if (x == x->father->children[RIGHT])
        x->father->children[RIGHT] = y;
    else
        x->father->children[LEFT] = y;

    y->children[RIGHT] = x;
    x->father = y;
}

//function that execute the transplant a sub-RaB tree
void transplant(StationNode* u, StationNode* v){
    if (u->father== NIL){
        root = v;
    }
    else if(u == u->father->children[LEFT]){
        u->father->children[LEFT]=v;
    }
    else{
        u->father->children[RIGHT]=v;
    }
    v->father=u->father;
}

//function that fix the conflicts with the properties of the RaB tree
void RaBInsertionFixUp(StationNode *z)
{
    StationNode *y = NIL;
    while (z->father->color == RED){
        if (z->father == z->father->father->children[LEFT])
        {
            y = z->father->father->children[RIGHT];
            if (y->color == RED)
            {
                z->father->color = BLACK;
                y->color = BLACK;
                z->father->father->color = RED;
                z = z->father->father;
            }
            else{
                if (z == z->father->children[RIGHT])
                {
                    z = z->father;
                    leftRotate(z);
                }
                z->father->color = BLACK;
                z->father->father->color = RED;
                rightRotate(z->father->father);
            } 
        }
        else if(z->father == z->father->father->children[RIGHT]){
            y = z->father->father->children[LEFT];
            if (y->color == RED)
            {
                z->father->color = BLACK;
                y->color = BLACK;
                z->father->father->color = RED;
                z = z->father->father;
            }
            else{
                if (z == z->father->children[LEFT])
                {
                    z = z->father;
                    rightRotate(z);
                }
                z->father->color = BLACK;
                z->father->father->color = RED;
                leftRotate(z->father->father);
            }
        }
    }
    root->color=BLACK;
}

// Function that execute the insertion of a new node in the RaB Tree
void RaBinsertion(StationNode *z)
{
    StationNode *y,*x;
    y = NIL;
    x= root;

    while (x != NIL)
    {
        y = x;

        if (z->distance < x->distance)
            x = x->children[LEFT];
        else
            x = x->children[RIGHT];
    }
    z->father = y;
    if (y == NIL)
        root = z;
    else if (z->distance < y->distance)
        y->children[LEFT] = z;
    else
        y->children[RIGHT] = z;

    z->children[LEFT] = NIL;
    z->children[RIGHT] = NIL;
    z->color = RED;
    RaBInsertionFixUp(z);
}

//function that fix the property of a RaB Tree after the deletion
void RaBDeletionFixUp(StationNode* x){
    StationNode* w = NIL;
    while (x!= root && x->color==BLACK){
        if(x == x->father->children[LEFT]){
            w = x->father->children[RIGHT];
            if(w->color==RED){
                w->color=BLACK;
                x->father->color=RED;
                leftRotate(x->father);
                w=x->father->children[RIGHT];
            }
            if(w->children[LEFT]->color==BLACK && w->children[RIGHT]->color==BLACK){
                w->color=RED;
                x=x->father;
            }
            else{
                if(w->children[RIGHT]->color==BLACK){
                    w->children[LEFT]->color=BLACK;
                    w->color=RED;
                    rightRotate(w);
                    w=x->father->children[RIGHT];
                }
                w->color=x->father->color;
                x->father->color=BLACK;
                w->children[RIGHT]->color=BLACK;
                leftRotate(x->father);
                x = root;
            }
        }
        else if(x == x->father->children[RIGHT]){
            w = x->father->children[LEFT];
            if(w->color==RED){
                w->color=BLACK;
                x->father->color=RED;

                rightRotate(x->father);
                w=x->father->children[LEFT];
            }
            if(w->children[RIGHT]->color==BLACK && w->children[LEFT]->color==BLACK){
                w->color=RED;
                x=x->father;
            }
            else{ 
                if(w->children[LEFT]->color==BLACK){
                    w->children[RIGHT]->color=BLACK;
                    w->color=RED;
                    leftRotate(w);
                    w=x->father->children[LEFT];
                }
                w->color=x->father->color;
                x->father->color=BLACK;
                w->children[LEFT]->color=BLACK;
                rightRotate(x->father);
                x = root;
            }
        }
    }
}

//function that execute the delation of a RBnode with it's adjustments to respect the properties
void RaBdelete(StationNode* z){
    StationNode* y = z;
    StationNode* x;
    short yOriginalColor = z->color;

    if (z->children[LEFT] == NIL){
        x=z->children[RIGHT];
        transplant(z,z->children[RIGHT]);
    }

    else if(z->children[RIGHT]== NIL){
        x = z->children[LEFT];
        transplant(z,z->children[LEFT]);
    }

    else{
        y=treeMinimum(z->children[RIGHT]);
        yOriginalColor = y->color;
        x = y->children[RIGHT];
        if (y->father==z){
            x->father=y;
        }
        else{
            transplant(y,y->children[RIGHT]);
            y->children[RIGHT]= z->children[RIGHT];
            y->children[RIGHT]->father=y;
        }
        transplant(z,y);
        y->children[LEFT]=z->children[LEFT];
        z->children[LEFT]->father=y;
        y->color=z->color;
    }
    deallocate(z);
    if(yOriginalColor == BLACK)
        RaBDeletionFixUp(x);

}

//function that add a new station to the road
int addStation(){
    int distance, nCars;
    int index;
    StationNode* toSearch;
    
    getToken();
    distance = atoi(token);

    index=scanRecentUsage(distance);

    if(index==FAILURE){
        toSearch = treeSearch(root, distance);
    }
    else{
        toSearch = recentUsage[index];
    }

    if(toSearch!=NIL)
        return FAILURE;

    getToken();
    nCars = atoi(token);

    StationNode* tmp = createStationNode(distance);
    tmp->h=initializeMaxHeap(nCars);

    if(nCars!=0){
        
        while (getToken())
        {
            insertMH(tmp->h, atoi(token));
        }
        insertMH(tmp->h, atoi(token));
    }
    RaBinsertion(tmp);
    recentUsage[recentIndex]=tmp;
    updateIndex();

    return SUCCESS;
}

//function that remove a station to the road with it's cars
int removeStation(){

    int station,index;
    getToken();

    station = atoi(token);
    StationNode *toDelate=NULL;

    index=scanRecentUsage(station);

    if(index==FAILURE){
        toDelate = treeSearch(root, station);
    }
    else{
        toDelate = recentUsage[index];
        recentUsage[index]=NULL;
    }

    if(toDelate==NIL)
        return FAILURE;
    else{
        RaBdelete(toDelate);
        return SUCCESS;
    }
}

//function that add a car from a station
int addCar(){

    int station,car,index;
    StationNode *toSearch=NULL;
    
    getToken();

    station = atoi(token);

    getToken();

    car = atoi(token);

    index=scanRecentUsage(station);

    if(index==FAILURE){
        toSearch = treeSearch(root, station);
    }
    else{
        toSearch = recentUsage[index];
    }
    if(toSearch==NIL)
        return FAILURE;
    else{
        return insertMH(toSearch->h, car);
    }
}

//function that remove a car from a station
int removeCar(){
    int station, car, index;
    StationNode *toSearch=NULL;

    getToken();
    station = atoi(token);
    getToken();
    car = atoi(token);

    index=scanRecentUsage(station);

    if(index==FAILURE){
        toSearch = treeSearch(root, station);
    }
    else{
        toSearch = recentUsage[index];
    }

    if(toSearch == NIL)
        return FAILURE;
    else{
        return deleteMH(toSearch->h, car);
    }
}

/*int searchPath(){

    int startingStation, arrivingStation;

    getToken()
    startingStation = atoi(token);
    getToken()
    arrivingStation = atoi(token);

    //TODO DEFINE THE ALGORITHM
}*/


int main(int argc, char const *argv[])
{
    //Initialization Important variables 
    NIL = createStationNode(-1);
    NIL->color = BLACK;
    root = NIL;
    NIL->children[LEFT]=NIL;
    NIL->children[RIGHT]=NIL;
    NIL->father=NIL;

    for (size_t i = 0; i < DIMENSION_RECENTLY_USED; i++)
    {
        recentUsage[i]=NULL;
    }
    

    //char *command = NULL;
    int Valid;

    //TODO to test file replace in fgets a pointer to file instead of stdin
    FILE* input;
    input =fopen("../Tests/open_109.txt","r");

    while (fgets(s, MAX_DIM_STRING,input))
    {
        s[strcspn(s, "\r\n")] = '\0';
        tokenIndex=0;
        getToken();

        //TODO IF SUCCESS CREATE ALGORITHM TO CALCULATE FORWARD AND BACKWARD OF A STATION

        if(strcmp(token,"aggiungi-stazione")==0){
            Valid = addStation();
            if(Valid == SUCCESS)
                //printf("stazione aggiunta\n");
                printf("aggiunta\n");
            else if(Valid == FAILURE)
                //printf("stazione non aggiunta\n");
                printf("non aggiunta\n");
        }
        else if(strcmp(token,"demolisci-stazione")==0){
            Valid = removeStation();
            if(Valid == SUCCESS)
                //printf("stazione demolita\n");
                printf("demolita\n");
            else if(Valid == FAILURE)
                //printf("stazione non demolita\n");
                printf("non demolita\n");
        }
        else if(strcmp(token,"aggiungi-auto")==0){
            Valid = addCar();
            if(Valid == SUCCESS)
                //printf("auto aggiunta\n");
                printf("aggiunta\n");
            else if(Valid == FAILURE)
                //printf("auto non aggiunta\n");
                printf("non aggiunta\n");
        }
        else if(strcmp(token,"rottama-auto")==0){
            Valid = removeCar();
            if(Valid == SUCCESS)
                //printf("auto rottamata\n");
                printf("rottamata\n");
            else if(Valid == FAILURE)
                //printf("auto non rottamata\n");
                printf("non rottamata\n");
        }
        else if(strcmp(token,"pianifica-percorso")==0){
            //TODO function that decide the optimal path to from start to finish, between two station.
            printf("Still do nothing\n");
        }
        
    }
    //TODO REMEMBER TO REMOVE
    fclose(input);
}
