/*
Code written by Apollonio Marco for the project of Algoritmi e Principi dell'Informatica
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
// CONSTANT AND COMMON RETURN VALUES OR REFERENCE VALUE

#define CHILDREN 2   // constant used to define dimension of RBtree node children
#define MAX_SIZE 512 // maximum size of a max heap

#define FAILURE -1
#define SUCCESS 1

#define DIMENSION_RECENTLY_USED 10 // dimension used for an array of recent used node

#define MAX_DIM_STRING 6000 // maximum dimension of string read in input. NB it's an approximation it should be around 5675
#define DIM_TOKEN 20        // maximum dimension of a substring of the input
#define DELIMETER ' '       // delimeter to create the tokens of the input string

// enumeration used to define the color of the RaBtree
enum nodeColor
{
    RED,
    BLACK
};

// enumeration used to define the Left and Right child of a RaBnode
enum Child
{
    LEFT,
    RIGHT
};

// Struct of max heap
/*typedef struct maxHeap
{
    int size;
    int allocated_size;
    int *array;
} maxHeap;*/
// Struct of a Red And Black Node
// For a Vehicle
typedef struct VehicleNode
{
    int autonomy; // In this case it will be the distance of the station from zero
    short color;
    struct VehicleNode *children[CHILDREN], *father; // children[0] = left, children[1] = right
} VehicleNode;

// Struct of a Red And Black Node
// For a Station
typedef struct StationNode
{
    int distance;                // In this case it will be the distance of the station from zero
    int maxForward, maxBackward; // maximum station can be traveled to in both direction
    int maxAuto;
    short color;
    VehicleNode *h;
    struct StationNode *children[CHILDREN], *father; // children[0] = left, children[1] = right
} StationNode;

// DEFINITION OF GLOBAL VARIABLES
StationNode *StationRoot = NULL;        // StationRoot of Red And Black Tree
StationNode *NIL_Station = NULL; // Sentinel Node, Always BLACK, initialized in main
                                 // For Station
VehicleNode *NIL_Vehicle = NULL; // For Vehicles

StationNode *recentUsage[DIMENSION_RECENTLY_USED]; // small buffer with the latest used node
int recentIndex = 0;

char s[MAX_DIM_STRING]; // string read in input
char token[DIM_TOKEN];  // token generated from the input string
int tokenIndex = 0;     // index used to know where the next token start when getToken fuction get called
int DEBUG = 0;
//////////////////////////////////////////////////////////////////////////////////
// HEADERS FUNCTIONS
//////////////////////////////////////////////////////////////////////////////////
// MACHINE STATE HEADERS
int addStation();
int removeStation();
int addCar();
int removeCar();
int searchPath();

void insertCar(StationNode *station, int autonomy);
//void insertCar(VehicleNode *root, int autonomy);
int deleteCar(StationNode *station, int autonomy);
// GLOBAL VARIABLE FUNCTIONS HEADERS
void updateIndex();
int scanRecentUsage(int value);
int getToken();

// VEHICLE FUNCTIONS
VehicleNode *VehicleCreateNode(int autonomy);
VehicleNode *VehicleSearch(VehicleNode *u, int value);
VehicleNode *VehicleMinimum(VehicleNode *x);
VehicleNode *VehicleMaximum(VehicleNode *x);
VehicleNode *VehicleSuccessor(VehicleNode *x);
VehicleNode *VehiclePredecessor(VehicleNode *x);
void VehicleInOrderWalk(VehicleNode *x);
VehicleNode *VehicleDeleteAll(VehicleNode *x);
VehicleNode *VehicleLeftRotate(VehicleNode *x, VehicleNode *root);
VehicleNode *VehicleRightRotate(VehicleNode *x, VehicleNode *root);
VehicleNode *VehicleTransplant(VehicleNode *u, VehicleNode *v, VehicleNode *root);
VehicleNode *VehicleInsertionFixUp(VehicleNode *z, VehicleNode *root);
VehicleNode *VehicleInsertion(VehicleNode *z, VehicleNode *root);
VehicleNode *VehicleDeletionFixUp(VehicleNode *x, VehicleNode *root);
VehicleNode *VehicleDelete(VehicleNode *z, VehicleNode *root);

// STATION FUNCTIONS
StationNode *StationCreateNode(int dist);
StationNode *StationSearch(StationNode *u, int value);
StationNode *StationMinimum(StationNode *x);
StationNode *StationMaximum(StationNode *x);
StationNode *StationSuccessor(StationNode *x);
StationNode *StationPredecessor(StationNode *x);
void deallocate(StationNode *z);
void StationInOrderWalk(StationNode *x);
void StationLeftRotate(StationNode *x);
void StationRightRotate(StationNode *x);
void StationTransplant(StationNode *u, StationNode *v);
void StationInsertionFixUp(StationNode *z);
void StationInsertion(StationNode *z);
void StationDeletionFixUp(StationNode *x);
void StationDelete(StationNode *z);
//////////////////////////////////////////////////////////////////////////////////
// MAIN
//////////////////////////////////////////////////////////////////////////////////

int main(int argc, char const *argv[])
{
    // Initialization Important variables
    NIL_Station = StationCreateNode(-1);
    NIL_Station->color = BLACK;
    NIL_Vehicle = VehicleCreateNode(-1);
    NIL_Vehicle->color = BLACK;

    StationRoot = NIL_Station;
    NIL_Station->children[LEFT] = NIL_Station;
    NIL_Station->children[RIGHT] = NIL_Station;
    NIL_Station->father = NIL_Station;

    NIL_Vehicle->children[LEFT] = NIL_Vehicle;
    NIL_Vehicle->children[RIGHT] = NIL_Vehicle;
    NIL_Vehicle->father = NIL_Vehicle;

    for (size_t i = 0; i < DIMENSION_RECENTLY_USED; i++)
    {
        recentUsage[i] = NULL;
    }

    // char *command = NULL;
    int Valid;

    // TODO to test file replace in fgets a pointer to file instead of stdin
    FILE *input;
    input = fopen("../Tests/open_110_modified.txt", "r");

    while (fgets(s, MAX_DIM_STRING, input))
    {
        NIL_Station->children[LEFT] = NIL_Station;
        NIL_Station->children[RIGHT] = NIL_Station;
        NIL_Station->father = NIL_Station;
        NIL_Station->color = BLACK;

        NIL_Vehicle->children[LEFT] = NIL_Vehicle;
        NIL_Vehicle->children[RIGHT] = NIL_Vehicle;
        NIL_Vehicle->father = NIL_Vehicle;
        NIL_Vehicle->color = BLACK;
        s[strcspn(s, "\r\n")] = '\0';
        tokenIndex = 0;
        getToken();

        // TODO IF SUCCESS CREATE ALGORITHM TO CALCULATE FORWARD AND BACKWARD OF A STATION
        if(strcmp(s, "demolisci-stazione 448951021") == 0)
            DEBUG = 1;


        if (strcmp(token, "aggiungi-stazione") == 0)
        {
            Valid = addStation();
            if (Valid == SUCCESS)
                // printf("stazione aggiunta\n");
                printf("aggiunta\n");
            else if (Valid == FAILURE)
                // printf("stazione non aggiunta\n");
                printf("non aggiunta\n");
        }
        else if (strcmp(token, "demolisci-stazione") == 0)
        {
            Valid = removeStation();
            if (Valid == SUCCESS)
                // printf("stazione demolita\n");
                printf("demolita\n");
            else if (Valid == FAILURE)
                // printf("stazione non demolita\n");
                printf("non demolita\n");
        }
        else if (strcmp(token, "aggiungi-auto") == 0)
        {
            Valid = addCar();
            if (Valid == SUCCESS)
                // printf("auto aggiunta\n");
                printf("aggiunta\n");
            else if (Valid == FAILURE)
                // printf("auto non aggiunta\n");
                printf("non aggiunta\n");
        }
        else if (strcmp(token, "rottama-auto") == 0)
        {
            Valid = removeCar();
            if (Valid == SUCCESS)
                // printf("auto rottamata\n");
                printf("rottamata\n");
            else if (Valid == FAILURE)
                // printf("auto non rottamata\n");
                printf("non rottamata\n");
        }
        else if (strcmp(token, "pianifica-percorso") == 0)
        {
            // TODO function that decide the optimal path to from start to finish, between two station.
            printf("Still do nothing\n");
        }
    }
    // TODO REMEMBER TO REMOVE
    fclose(input);
}

//////////////////////////////////////////////////////////////////////////////////
// MACHINE STATE FUNCTIONS
//////////////////////////////////////////////////////////////////////////////////

// function that add a new station to the road
int addStation()
{
    int distance, nCars;
    int index;
    StationNode *toSearch;

    getToken();
    distance = atoi(token);

    index = scanRecentUsage(distance);

    if (index == FAILURE)
    {
        toSearch = StationSearch(StationRoot, distance);
    }
    else
    {
        toSearch = recentUsage[index];
    }

    if (toSearch != NIL_Station)
        return FAILURE;

    getToken();
    nCars = atoi(token);

    StationNode *station_tmp = StationCreateNode(distance);

    if (nCars != 0)
    {
        while (getToken())
        {
            insertCar(station_tmp, atoi(token));
        }
        insertCar(station_tmp, atoi(token));
        //vehicle_tmp = VehicleCreateNode(atoi(token));
        //VehicleInsertion(vehicle_tmp, station_tmp->h);
    }
    StationInsertion(station_tmp);
    recentUsage[recentIndex] = station_tmp;
    updateIndex();

    return SUCCESS;
}

// function that remove a station to the road with it's cars
int removeStation()
{

    int station, index;
    getToken();

    station = atoi(token);
    StationNode *toDelate = NULL;

    index = scanRecentUsage(station);

    if (index == FAILURE)
    {
        toDelate = StationSearch(StationRoot, station);
    }
    else
    {
        toDelate = recentUsage[index];
        recentUsage[index] = NULL;
    }

    if (toDelate == NIL_Station)
        return FAILURE;
    else
    {
        StationDelete(toDelate);
        return SUCCESS;
    }
}

// function that add a car from a station
int addCar()
{

    int station, car, index;
    StationNode *toSearch = NULL;

    getToken();

    station = atoi(token);

    getToken();

    car = atoi(token);

    index = scanRecentUsage(station);

    if (index == FAILURE)
    {
        toSearch = StationSearch(StationRoot, station);
    }
    else
    {
        toSearch = recentUsage[index];
    }
    if (toSearch == NIL_Station)
        return FAILURE;
    else
    {
        insertCar(toSearch, car);
        return SUCCESS;
    }
}

// function that remove a car from a station
int removeCar()
{
    int station, car, index;
    StationNode *toSearch = NULL;

    getToken();
    station = atoi(token);
    getToken();
    car = atoi(token);

    index = scanRecentUsage(station);

    if (index == FAILURE)
    {
        toSearch = StationSearch(StationRoot, station);
    }
    else
    {
        toSearch = recentUsage[index];
    }

    if (toSearch == NIL_Station)
        return FAILURE;
    else
    {
        return deleteCar(toSearch, car);
    }
}

void insertCar(StationNode *station, int autonomy)
//void insertCar(VehicleNode *root, int autonomy)
{
    VehicleNode *tmp = VehicleCreateNode(autonomy);

    if(autonomy > station->maxAuto)
        station->maxAuto=autonomy;

    station->h = VehicleInsertion(tmp,station->h);
    //root = VehicleInsertion(tmp,root);
}

int deleteCar(StationNode *station, int autonomy)
{
    VehicleNode *toDelate;

    toDelate = VehicleSearch(station->h, autonomy);

    if(toDelate == NIL_Vehicle)
        return FAILURE;
    else
    {

        station->h = VehicleDelete(toDelate, station->h);
        return SUCCESS;
    }
        
}

int searchPath()
{

    int startingStation, arrivingStation;

    getToken();
    startingStation = atoi(token);
    getToken();
    arrivingStation = atoi(token);

    if(startingStation == arrivingStation)
        return SUCCESS;

    return FAILURE;
    // TODO DEFINE THE ALGORITHM
}

//////////////////////////////////////////////////////////////////////////////////
// GLOBAL VARIABLES FUNCTIONS
//////////////////////////////////////////////////////////////////////////////////

// update the index of the recentUsage array
void updateIndex()
{
    recentIndex = (recentIndex + 1) % DIMENSION_RECENTLY_USED;
}

// fuction that scan RecentUsage array and return the index of the array if founded, FAILURE if not
int scanRecentUsage(int value)
{
    int i;
    for (i = 0; i < DIMENSION_RECENTLY_USED; i++)
    {
        if (recentUsage[i] != NULL && recentUsage[i]->distance == value)
        {
            return i;
        }
    }
    return FAILURE;
}

// function that generate the token (substring)
int getToken()
{
    int len = strlen(s);
    int i;
    for (i = 0; tokenIndex < len; i++, tokenIndex++)
    {
        if (s[tokenIndex] == DELIMETER)
        {
            token[i] = '\0';
            tokenIndex++;
            break;
        }
        else
            token[i] = s[tokenIndex];
    }
    if (tokenIndex >= len)
    {
        token[i] = '\0';
        return 0;
    }
    else
        return 1;
}

//////////////////////////////////////////////////////////////////////////////////
// VEHICLE RaB FUNCTIONS
//////////////////////////////////////////////////////////////////////////////////

// Creation of a node
VehicleNode *VehicleCreateNode(int autonomy)
{
    VehicleNode *newnode;
    newnode = (VehicleNode *)malloc(sizeof(VehicleNode));
    newnode->autonomy = autonomy;
    newnode->color = RED;
    newnode->children[0] = NIL_Vehicle;
    newnode->children[1] = NIL_Vehicle;
    newnode->father = NIL_Vehicle;

    return newnode;
}

// function that execute the search of a node by it's value,
// it return the node, if it's not present it return a pointer to NIL_Vehicle
VehicleNode *VehicleSearch(VehicleNode *u, int value)
{
    if (u == NIL_Vehicle || value == u->autonomy)
    {
        return u;
    }
    if (value < u->autonomy)
    {
        return VehicleSearch(u->children[LEFT], value);
    }
    else
        return VehicleSearch(u->children[RIGHT], value);
}

// function that execute the search of the minimum value preset in a Binary Tree,
// function valid of Red And Black Tree
VehicleNode *VehicleMinimum(VehicleNode *x)
{
    while (x->children[LEFT] != NIL_Vehicle)
    {
        x = x->children[LEFT];
    }
    return x;
}

// function that execute the search of the maximum value preset in a Binary Tree,
//  function valid of Red And Black Tree
VehicleNode *VehicleMaximum(VehicleNode *x)
{
    while (x->children[RIGHT] != NIL_Vehicle)
    {
        x = x->children[RIGHT];
    }
    return x;
}

// function that execute the search of the successor of a node in a Binary Tree,
//  function valid of Red And Black Tree
VehicleNode *VehicleSuccessor(VehicleNode *x)
{
    if (x->children[RIGHT] != NIL_Vehicle)
    {
        return VehicleMinimum(x->children[RIGHT]);
    }
    VehicleNode *y = x->father;
    while (y != NIL_Vehicle && x == y->children[RIGHT])
    {
        x = y;
        y = y->father;
    }
    return y;
}

// function that execute the search of the predecessor of a node in a Binary Tree,
// function valid of Red And Black Tree
VehicleNode *VehiclePredecessor(VehicleNode *x)
{
    if (x->children[LEFT] != NIL_Vehicle)
    {
        return VehicleMaximum(x->children[LEFT]);
    }
    VehicleNode *y = x->father;
    while (y != NIL_Vehicle && x == y->children[LEFT])
    {
        x = y;
        y = y->father;
    }
    return y;
}

// function that execute the in-order tree walk
// project usage: probably 0 but leave it here
void VehicleInOrderWalk(VehicleNode *x)
{
    if (x != NIL_Vehicle)
    {
        VehicleInOrderWalk(x->children[LEFT]);
        printf("%d ", x->autonomy);
        VehicleInOrderWalk(x->children[RIGHT]);
    }
}

// function that eliminate an entire RaB tree of vehicle

VehicleNode *VehicleDeleteAll(VehicleNode *x)
{
    if (x != NIL_Vehicle)
    {
        x->children[LEFT] = VehicleDeleteAll(x->children[LEFT]);
        x->children[RIGHT] = VehicleDeleteAll(x->children[RIGHT]);

        x->father=NULL;
        free(x);
        //return x;
    }
    
    return NULL;
}

// Function that execute the left rotate
VehicleNode *VehicleLeftRotate(VehicleNode *x, VehicleNode *root)
{
    VehicleNode *y = x->children[RIGHT];

    x->children[RIGHT] = y->children[LEFT];

    if (y->children[LEFT] != NIL_Vehicle)
        y->children[LEFT]->father = x;

    y->father = x->father;

    if (x->father == NIL_Vehicle)
        root = y;

    else if (x == x->father->children[LEFT])
        x->father->children[LEFT] = y;
    else
        x->father->children[RIGHT] = y;

    y->children[LEFT] = x;
    x->father = y;

    return root;
}

// Function that execute the right rotate
VehicleNode *VehicleRightRotate(VehicleNode *x, VehicleNode *root)
{
    VehicleNode *y = x->children[LEFT];

    x->children[LEFT] = y->children[RIGHT];

    if (y->children[RIGHT] != NIL_Vehicle)
        y->children[RIGHT]->father = x;

    y->father = x->father;

    if (x->father == NIL_Vehicle)
        root = y;

    else if (x == x->father->children[RIGHT])
        x->father->children[RIGHT] = y;
    else
        x->father->children[LEFT] = y;

    y->children[RIGHT] = x;
    x->father = y;

    return root;
}

// function that execute the transplant a sub-RaB tree
VehicleNode *VehicleTransplant(VehicleNode *u, VehicleNode *v, VehicleNode *root)
{
    if (u->father == NIL_Vehicle)
    {
        root = v;
    }
    else if (u == u->father->children[LEFT])
    {
        u->father->children[LEFT] = v;
    }
    else
    {
        u->father->children[RIGHT] = v;
    }
    v->father = u->father;

    return root;
}

// function that fix the conflicts with the properties of the RaB tree
VehicleNode *VehicleInsertionFixUp(VehicleNode *z, VehicleNode *root)
{
    VehicleNode *y = NIL_Vehicle;
    while (z->father->color == RED)
    {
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
            else
            {
                if (z == z->father->children[RIGHT])
                {
                    z = z->father;
                    root = VehicleLeftRotate(z, root);
                }
                z->father->color = BLACK;
                z->father->father->color = RED;
                root = VehicleRightRotate(z->father->father, root);
            }
        }
        else //if (z->father == z->father->father->children[RIGHT])
        {
            y = z->father->father->children[LEFT];
            if (y->color == RED)
            {
                z->father->color = BLACK;
                y->color = BLACK;
                z->father->father->color = RED;
                z = z->father->father;
            }
            else
            {
                if (z == z->father->children[LEFT])
                {
                    z = z->father;
                    root = VehicleRightRotate(z, root);
                }
                z->father->color = BLACK;
                z->father->father->color = RED;
                root = VehicleLeftRotate(z->father->father, root);
            }
        }
    }
    root->color = BLACK;
    return root;
}

// Function that execute the insertion of a new node in the RaB Tree
VehicleNode *VehicleInsertion(VehicleNode *z, VehicleNode *root)
{
    VehicleNode *y, *x;
    y = NIL_Vehicle;
    x = root;

    while (x != NIL_Vehicle)
    {
        y = x;

        if (z->autonomy < x->autonomy)
            x = x->children[LEFT];
        else
            x = x->children[RIGHT];
    }
    z->father = y;
    if (y == NIL_Vehicle)
        root = z;
    else if (z->autonomy < y->autonomy)
        y->children[LEFT] = z;
    else
        y->children[RIGHT] = z;

    z->children[LEFT] = NIL_Vehicle;
    z->children[RIGHT] = NIL_Vehicle;
    z->color = RED;
    root = VehicleInsertionFixUp(z, root);
    return root;
}

// function that fix the property of a RaB Tree after the deletion
VehicleNode *VehicleDeletionFixUp(VehicleNode *x, VehicleNode *root)
{
    VehicleNode *w = NIL_Vehicle;
    while (x != root && x->color == BLACK)
    {
        if (x == x->father->children[LEFT])
        {
            w = x->father->children[RIGHT];
            if (w->color == RED)
            {
                w->color = BLACK;
                x->father->color = RED;
                root = VehicleLeftRotate(x->father, root);
                w = x->father->children[RIGHT];
            }
            if (w->children[LEFT]->color == BLACK && w->children[RIGHT]->color == BLACK)
            {
                w->color = RED;
                x = x->father;
            }
            else
            {
                if (w->children[RIGHT]->color == BLACK)
                {
                    w->children[LEFT]->color = BLACK;
                    w->color = RED;
                    root = VehicleRightRotate(w, root);
                    w = x->father->children[RIGHT];
                }
                w->color = x->father->color;
                x->father->color = BLACK;
                w->children[RIGHT]->color = BLACK;
                root = VehicleLeftRotate(x->father, root);
                x = root;
            }
        }
        else if (x == x->father->children[RIGHT])
        {
            w = x->father->children[LEFT];
            if (w->color == RED)
            {
                w->color = BLACK;
                x->father->color = RED;

                root = VehicleRightRotate(x->father, root);
                w = x->father->children[LEFT];
            }
            if (w->children[RIGHT]->color == BLACK && w->children[LEFT]->color == BLACK)
            {
                w->color = RED;
                x = x->father;
            }
            else
            {
                if (w->children[LEFT]->color == BLACK)
                {
                    w->children[RIGHT]->color = BLACK;
                    w->color = RED;
                    root = VehicleLeftRotate(w, root);
                    w = x->father->children[LEFT];
                }
                w->color = x->father->color;
                x->father->color = BLACK;
                w->children[LEFT]->color = BLACK;
                root = VehicleRightRotate(x->father, root);
                x = root;
            }
        }
    }
    return root;
}

// function that execute the delation of a RBnode with it's adjustments to respect the properties
VehicleNode *VehicleDelete(VehicleNode *z, VehicleNode *root)
{
    VehicleNode *y = z;
    VehicleNode *x;
    short yOriginalColor = z->color;

    if (z->children[LEFT] == NIL_Vehicle)
    {
        x = z->children[RIGHT];
        root = VehicleTransplant(z, z->children[RIGHT], root);
    }

    else if (z->children[RIGHT] == NIL_Vehicle)
    {
        x = z->children[LEFT];
        root = VehicleTransplant(z, z->children[LEFT], root);
    }

    else
    {
        y = VehicleMinimum(z->children[RIGHT]);
        yOriginalColor = y->color;
        x = y->children[RIGHT];
        if (y->father == z)
        {
            x->father = y;
        }
        else
        {
            root = VehicleTransplant(y, y->children[RIGHT], root);
            y->children[RIGHT] = z->children[RIGHT];
            y->children[RIGHT]->father = y;
        }
        root = VehicleTransplant(z, y, root);
        y->children[LEFT] = z->children[LEFT];
        z->children[LEFT]->father = y;
        y->color = z->color;
    }
    // deallocate(z);
    free(z);
    if (yOriginalColor == BLACK)
        root = VehicleDeletionFixUp(x, root);

    return root;
}

//////////////////////////////////////////////////////////////////////////////////
// STATION RaB FUNCTIONS
//////////////////////////////////////////////////////////////////////////////////

// creation of a node
StationNode *StationCreateNode(int dist)
{
    StationNode *newnode;
    newnode = (StationNode *)malloc(sizeof(StationNode));
    newnode->distance = dist;
    newnode->color = RED;
    newnode->h = NIL_Vehicle;
    newnode->maxForward=0;
    newnode->maxBackward=0;
    newnode->maxAuto = -1;
    newnode->children[0] = NIL_Station;
    newnode->children[1] = NIL_Station;
    newnode->father = NIL_Station;

    return newnode;
}

// function that execute the search of a node by it's value,
// it return the node, if it's not present it return a pointer to NIL_Station
StationNode *StationSearch(StationNode *u, int value)
{
    if (u == NIL_Station || value == u->distance)
    {
        return u;
    }
    if (value < u->distance)
    {
        return StationSearch(u->children[LEFT], value);
    }
    else
        return StationSearch(u->children[RIGHT], value);
}

// function that execute the search of the minimum value preset in a Binary Tree,
// function valid of Red And Black Tree
StationNode *StationMinimum(StationNode *x)
{
    while (x->children[LEFT] != NIL_Station)
    {
        x = x->children[LEFT];
    }
    return x;
}

// function that execute the search of the maximum value preset in a Binary Tree,
//  function valid of Red And Black Tree
StationNode *StationMaximum(StationNode *x)
{
    while (x->children[RIGHT] != NIL_Station)
    {
        x = x->children[RIGHT];
    }
    return x;
}

// function that execute the search of the successor of a node in a Binary Tree,
//  function valid of Red And Black Tree
StationNode *StationSuccessor(StationNode *x)
{
    if (x->children[RIGHT] != NIL_Station)
    {
        return StationMinimum(x->children[RIGHT]);
    }
    StationNode *y = x->father;
    while (y != NIL_Station && x == y->children[RIGHT])
    {
        x = y;
        y = y->father;
    }
    return y;
}

// function that execute the search of the predecessor of a node in a Binary Tree,
// function valid of Red And Black Tree
StationNode *StationPredecessor(StationNode *x)
{
    if (x->children[LEFT] != NIL_Station)
    {
        return StationMaximum(x->children[LEFT]);
    }
    StationNode *y = x->father;
    while (y != NIL_Station && x == y->children[LEFT])
    {
        x = y;
        y = y->father;
    }
    return y;
}

// function that execute the deletion of a RBnode and it's element. NB: NODE PASSED AS A PARAMETER
void deallocate(StationNode *z)
{
    if (z->h != NULL)
    {
        // TODO Create function that delate all the RaB Node of the Vehicles
        //free(z->h);
        z->h = VehicleDeleteAll(z->h);
    }
    //z->father = NULL;
    //z->children[LEFT] = NULL;
    //z->children[RIGHT] = NULL;
    free(z);
}

// function that execute the in-order tree walk
// project usage: probably 0 but leave it here
void StationInOrderWalk(StationNode *x)
{
    if (x != NIL_Station)
    {
        StationInOrderWalk(x->children[LEFT]);
        printf("%d ", x->distance);
        StationInOrderWalk(x->children[RIGHT]);
    }
}

// Function that execute the left rotate
void StationLeftRotate(StationNode *x)
{
    StationNode *y = x->children[RIGHT];

    x->children[RIGHT] = y->children[LEFT];

    if (y->children[LEFT] != NIL_Station)
        y->children[LEFT]->father = x;

    y->father = x->father;

    if (x->father == NIL_Station)
        StationRoot = y;

    else if (x == x->father->children[LEFT])
        x->father->children[LEFT] = y;
    else
        x->father->children[RIGHT] = y;

    y->children[LEFT] = x;
    x->father = y;
}

// Function that execute the right rotate
void StationRightRotate(StationNode *x)
{
    StationNode *y = x->children[LEFT];

    x->children[LEFT] = y->children[RIGHT];

    if (y->children[RIGHT] != NIL_Station)
        y->children[RIGHT]->father = x;

    y->father = x->father;

    if (x->father == NIL_Station)
        StationRoot = y;

    else if (x == x->father->children[RIGHT])
        x->father->children[RIGHT] = y;
    else
        x->father->children[LEFT] = y;

    y->children[RIGHT] = x;
    x->father = y;
}

// function that execute the transplant a sub-RaB tree
void StationTransplant(StationNode *u, StationNode *v)
{
    if (u->father == NIL_Station)
    {
        StationRoot = v;
    }
    else if (u == u->father->children[LEFT])
    {
        u->father->children[LEFT] = v;
    }
    else
    {
        u->father->children[RIGHT] = v;
    }
    v->father = u->father;
}

// function that fix the conflicts with the properties of the RaB tree
void StationInsertionFixUp(StationNode *z)
{
    StationNode *y = NIL_Station;
    while (z->father->color == RED)
    {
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
            else
            {
                if (z == z->father->children[RIGHT])
                {
                    z = z->father;
                    StationLeftRotate(z);
                }
                z->father->color = BLACK;
                z->father->father->color = RED;
                StationRightRotate(z->father->father);
            }
        }
        else //if (z->father == z->father->father->children[RIGHT])
        {
            y = z->father->father->children[LEFT];
            if (y->color == RED)
            {
                z->father->color = BLACK;
                y->color = BLACK;
                z->father->father->color = RED;
                z = z->father->father;
            }
            else
            {
                if (z == z->father->children[LEFT])
                {
                    z = z->father;
                    StationRightRotate(z);
                }
                z->father->color = BLACK;
                z->father->father->color = RED;
                StationLeftRotate(z->father->father);
            }
        }
    }
    StationRoot->color = BLACK;
}

// Function that execute the insertion of a new node in the RaB Tree
void StationInsertion(StationNode *z)
{
    StationNode *y, *x;
    y = NIL_Station;
    x = StationRoot;

    while (x != NIL_Station)
    {
        y = x;

        if (z->distance < x->distance)
            x = x->children[LEFT];
        else
            x = x->children[RIGHT];
    }
    z->father = y;
    if (y == NIL_Station)
    {
        StationRoot = z;
    }
        
    else if (z->distance < y->distance)
    {
        y->children[LEFT] = z;
    }
        
    else
    {
        y->children[RIGHT] = z;
    }
    
    z->children[LEFT] = NIL_Station;
    z->children[RIGHT] = NIL_Station;
    z->color = RED;
    StationInsertionFixUp(z);
}

// function that fix the property of a RaB Tree after the deletion
void StationDeletionFixUp(StationNode *x)
{
    StationNode *w = NIL_Station;
    while (x != StationRoot && x->color == BLACK)
    {
        if (x == x->father->children[LEFT])
        {
            w = x->father->children[RIGHT];
            if (w->color == RED)
            {
                w->color = BLACK;
                x->father->color = RED;
                StationLeftRotate(x->father);
                w = x->father->children[RIGHT];
            }
            if (w->children[LEFT]->color == BLACK && w->children[RIGHT]->color == BLACK)
            {
                w->color = RED;
                x = x->father;
            }
            else
            {
                if (w->children[RIGHT]->color == BLACK)
                {
                    w->children[LEFT]->color = BLACK;
                    w->color = RED;
                    StationRightRotate(w);
                    w = x->father->children[RIGHT];
                }
                w->color = x->father->color;
                x->father->color = BLACK;
                w->children[RIGHT]->color = BLACK;
                StationLeftRotate(x->father);
                x = StationRoot;
            }
        }
        else if (x == x->father->children[RIGHT])
        {
            w = x->father->children[LEFT];
            if (w->color == RED)
            {
                w->color = BLACK;
                x->father->color = RED;

                StationRightRotate(x->father);
                w = x->father->children[LEFT];
            }
            if (w->children[RIGHT]->color == BLACK && w->children[LEFT]->color == BLACK)
            {
                w->color = RED;
                x = x->father;
            }
            else
            {
                if (w->children[LEFT]->color == BLACK)
                {
                    w->children[RIGHT]->color = BLACK;
                    w->color = RED;
                    StationLeftRotate(w);
                    w = x->father->children[LEFT];
                }
                w->color = x->father->color;
                x->father->color = BLACK;
                w->children[LEFT]->color = BLACK;
                StationRightRotate(x->father);
                x = StationRoot;
            }
        }
    }
}

// function that execute the deletion of a RBnode with it's adjustments to respect the properties
void StationDelete(StationNode *z)
{
    StationNode *y = z;
    StationNode *x = NIL_Station;
    short yOriginalColor = y->color;

    if (z->children[LEFT] == NIL_Station)
    {
        x = z->children[RIGHT];
        StationTransplant(z, z->children[RIGHT]);
        //deallocate(z);
    }

    else if (z->children[RIGHT] == NIL_Station)
    {
        x = z->children[LEFT];
        StationTransplant(z, z->children[LEFT]);
        //deallocate(z);
    }

    else
    {
        y = StationMinimum(z->children[RIGHT]);
        yOriginalColor = y->color;
        x = y->children[RIGHT];
        if (y->father == z)
        {
            x->father = y;
        }
        else
        {
            StationTransplant(y, y->children[RIGHT]);
            y->children[RIGHT] = z->children[RIGHT];
            y->children[RIGHT]->father = y;
        }
        StationTransplant(z, y);
        y->children[LEFT] = z->children[LEFT];
        z->children[LEFT]->father = y;
        y->color = z->color;
        //deallocate(y);
    }
    if (yOriginalColor == BLACK)
        StationDeletionFixUp(x);
    
}