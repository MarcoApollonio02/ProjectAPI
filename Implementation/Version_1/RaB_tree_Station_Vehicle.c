/*
Code written by Apollonio Marco for the project of Algoritmi e Principi dell'Informatica
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CHILDREN 2   // constant used to define dimension of RBtree node children
#define MAX_SIZE 512 // maximum size of a max heap

#define FAILURE -1
#define SUCCESS 1

#define FORWARD 1
#define BACKWARD 0

#define DIMENSION_RECENTLY_USED 10 // dimension used for an array of recent used node

#define MAX_DIM_STRING 6000 // maximum dimension of string read in input. NB it's an approximation it should be around 5675
#define DIM_TOKEN 20        // maximum dimension of a substring of the input
#define DELIMETER ' '       // delimeter to create the tokens of the input string

// enumeration used to define the color of the RaBtree
typedef enum nodeColor
{
    RED,
    BLACK
} Color;

// enumeration used to define the Left and Right child of a RaBnode
enum Child
{
    LEFT,
    RIGHT
};

typedef enum RecalType
{
    ADD_STATION,
    DEMOLISH_STATION,
    ADD_VEHICLE,
    DEMOLISH_VEHICLE
} RecalType;

typedef struct VehicleNode
{
    int autonomy;
    Color color;
    struct VehicleNode *children[CHILDREN], *father; // children[0] = left, children[1] = right
} VehicleNode;

typedef struct StationData
{
    int distance;
    int maxAuto;
    int maxForward;
    int maxBackward;

    VehicleNode *h;
} StationData;

typedef struct StationNode
{
    // int distance;
    StationData *sData;
    Color color;
    struct StationNode *children[CHILDREN], *father; // children[0] = left, children[1] = right
} StationNode;

typedef struct DeckNode
{
    StationNode *station;
    struct DeckNode *next;
    struct DeckNode *previous;
} DeckNode;

typedef struct Deck
{
    DeckNode *head;
    DeckNode *tail;
    int length;
} Deck;

StationNode *recentUsage[DIMENSION_RECENTLY_USED]; // small buffer with the latest used node
int recentIndex = 0;

char str[MAX_DIM_STRING]; // string read in input
char token[DIM_TOKEN];    // token generated from the input string
int tokenIndex = 0;       // index used to know where the next token start when getToken fuction get called

//////////////////////////////////////////////////////////////////////////////////
// HEADERS FUNCTIONS
//////////////////////////////////////////////////////////////////////////////////
// MACHINE STATE HEADERS

short StationInsert(StationNode **root, int n);

short StationDemolish(StationNode **root, int n);

short VehicleInsertFromStation(StationNode **root, int distance);

short VehicleDemolishFromStation(StationNode **root, int distance);

void RecalibrateNode(StationNode *root, StationNode *x, int value, RecalType type);
void RecalibrateOtherNode(StationNode *root, int value, RecalType type);

int calculateMaxForward(StationNode *x);
int calculateMaxBackward(StationNode *x);

Deck *searchPath(StationNode **root, int start, int finish);

void pathFinderForward(Deck *pathResult, StationNode *Finish, StationNode *Start, short isForward);
void pathFinderBackward(Deck *pathResult, StationNode *Finish, StationNode *Start, short isBackward);

Deck *canBeReached(StationNode *station, StationNode *limit, short isForward);

// GLOBAL VARIABLE FUNCTIONS HEADERS
void updateIndex();
int scanRecentUsage(int value);
int getToken();

// DECK FUNCTIONS
DeckNode *DeckCreateNode(StationNode *station);
void DeckDeleteNode(DeckNode *node);
Deck *DeckInitializer();
void DeckDestructor(Deck *deck);
void DeckPush(Deck *deck, StationNode *station);
void DeckEnqueue(Deck *deck, StationNode *station);
StationNode *DeckPop(Deck *deck);
StationNode *DeckPeek(Deck *deck);
StationNode *DeckDequeue(Deck *deck);
void concatDeck(Deck *principal, Deck *toConcat, short isForward);

// VEHICLE FUNCTIONS
VehicleNode *VehicleCreateNode(int dist);
VehicleNode *VehicleUncleNode(VehicleNode *x);
short VehicleIsOnLeft(VehicleNode *x);
VehicleNode *VehicleSiblingNode(VehicleNode *x);
void VehicleMoveDown(VehicleNode *x, VehicleNode *nParent);
short VehicleHasRedChild(VehicleNode *x);
void VehicleLeftRotate(VehicleNode **root, VehicleNode *x);
void VehicleRightRotate(VehicleNode **root, VehicleNode *x);
void VehicleSwapColors(VehicleNode *x1, VehicleNode *x2);
void VehicleSwapValues(VehicleNode *u, VehicleNode *v);
void VehicleFixRedRed(VehicleNode **root, VehicleNode *x);
VehicleNode *VehicleSuccessor(VehicleNode *x);
VehicleNode *VehicleReplace(VehicleNode *x);
void VehicleDelete(VehicleNode **root, VehicleNode *v);
void VehicleFixDoubleBlack(VehicleNode **root, VehicleNode *x);
VehicleNode *VehicleSearchForInsert(VehicleNode **root, int value);
VehicleNode *VehicleSearchForDemolish(VehicleNode **root, int value);
void VehicleInOrderWalk(VehicleNode *x);
VehicleNode *VehicleMaximum(VehicleNode *x);
VehicleNode *VehicleMinimum(VehicleNode *x);
void VehicleDeleteAll(VehicleNode **root);
short VehicleInsert(VehicleNode **root, int n);
short VehicleDemolish(VehicleNode **root, int n);

// STATION FUNCTIONS
StationNode *StationCreateNode(int dist);
StationNode *StationUncleNode(StationNode *x);
short StationIsOnLeft(StationNode *x);
StationNode *StationSiblingNode(StationNode *x);
void StationMoveDown(StationNode *x, StationNode *nParent);
short StationHasRedChild(StationNode *x);
void StationLeftRotate(StationNode **root, StationNode *x);
void StationRightRotate(StationNode **root, StationNode *x);
void StationSwapColors(StationNode *x1, StationNode *x2);
void StationSwapValues(StationNode *u, StationNode *v);
void StationFixRedRed(StationNode **root, StationNode *x);
StationNode *StationPredecessor(StationNode *x);
StationNode *StationSuccessor(StationNode *x);
StationNode *StationReplace(StationNode *x);
void StationDelete(StationNode **root, StationNode *v);
void StationFixDoubleBlack(StationNode **root, StationNode *x);
StationNode *StationSearch(StationNode **root, int value);
void StationInOrderWalk(StationNode *x);
StationNode *StationMaximum(StationNode *x);
StationNode *StationMinimum(StationNode *x);
void StationDeallocateNode(StationNode *x);
void StationDeleteAll(StationNode **root);
void DeallocateRoot(StationNode **root);

// TODO MODIFY STATION SWITCH DATA TO SWITCH NOT
// JUST A VALUE BUT AN ENTIRE STUCTURE

// TODO MODIFY STATION DELATE ALL THAT HAVE TO FREE
// THE STRUCTURE AFTER DELETING THE VEHICLE TREE

int main(int argc, char const *argv[])
{

    StationNode *SRoot = NULL;

    // TODO CAN BE USED
    // BUT WATCH OUT TO DATA SWAPS
    /*for (size_t i = 0; i < DIMENSION_RECENTLY_USED; i++)
    {
        recentUsage[i] = NULL;
    }*/

    // char *command = NULL;
    int Valid = 0;

    // TODO to test file replace in fgets a pointer to file instead of stdin
    FILE *input;
    input = fopen("../Tests/open_109.txt", "r");

    while (fgets(str, MAX_DIM_STRING, input))
    {

        str[strcspn(str, "\r\n")] = '\0';

        if(strcmp(str, "rottama-auto 128995958 30305620")==0)
        {
            int flag =1;
        }
        tokenIndex = 0;
        getToken();
        // TODO IF SUCCESS CREATE ALGORITHM TO CALCULATE FORWARD AND BACKWARD OF A STATION

        if (strcmp(token, "aggiungi-stazione") == 0)
        {
            getToken();
            Valid = StationInsert(&SRoot, atoi(token));
            if (Valid == SUCCESS)
            {
                printf("aggiunta");
            }

            else if (Valid == FAILURE)
                // printf("stazione non aggiunta\n");
                printf("non aggiunta");
        }
        else if (strcmp(token, "demolisci-stazione") == 0)
        {
            getToken();
            Valid = StationDemolish(&SRoot, atoi(token));
            if (Valid == SUCCESS)
                printf("demolita");

            else if (Valid == FAILURE)
                printf("non demolita");
        }
        else if (strcmp(token, "aggiungi-auto") == 0)
        {
            getToken();
            Valid = VehicleInsertFromStation(&SRoot, atoi(token));

            if (Valid == SUCCESS)
                printf("aggiunta");

            else if (Valid == FAILURE)
                printf("non aggiunta");
        }
        else if (strcmp(token, "rottama-auto") == 0)
        {
            getToken();
            Valid = VehicleDemolishFromStation(&SRoot, atoi(token));
            if (Valid == SUCCESS)
                printf("rottamata");
            else if (Valid == FAILURE)
                printf("non rottamata");
        }
        else if (strcmp(token, "pianifica-percorso") == 0)
        {
            // TODO function that decide the optimal path to from start to finish, between two station.
            // QUEUE WHEN CREATED WILL BE PASSED AS AN ARGUMENT OF THE FUNCTION
            getToken();
            int start = atoi(token);
            getToken();
            int finish = atoi(token);

            Deck *pathResult = searchPath(&SRoot, start, finish);
            
            if (pathResult == NULL || pathResult->head == NULL)
            {
                printf("nessun percorso");
            }
            else
            {
                StationNode *tmp;
                if (start < finish)
                {
                    while (pathResult->head != NULL)
                    {
                        tmp = DeckPop(pathResult);
                        if (pathResult->head != NULL)
                            printf("%d ", tmp->sData->distance);
                        else
                            printf("%d", tmp->sData->distance);
                    }
                }
                else
                {
                    while (pathResult->head != NULL)
                    {
                        
                        tmp = DeckDequeue(pathResult);
                        //tmp = DeckPop(pathResult);
                        if (pathResult->head != NULL)
                            printf("%d ", tmp->sData->distance);
                        else
                            printf("%d", tmp->sData->distance);
                    }
                }
            }

            DeckDestructor(pathResult);
        }
        printf("\n");
    }
    // TODO REMEMBER TO REMOVE
    fclose(input);

    StationDeleteAll(&SRoot);

    return 0;
}
//////////////////////////////////////////////////////////////////////////////////
// MACHINE STATE FUNCTIONS
//////////////////////////////////////////////////////////////////////////////////

// insertion of a new station, if already present return FAILURE
short StationInsert(StationNode **root, int distance)
{
    StationNode *temp = NULL;

    if (*root != NULL)
    {
        temp = StationSearch(root, distance);

        if (temp->sData->distance == distance)
        {
            return FAILURE;
        }
    }

    StationNode *newNode = StationCreateNode(distance);
    int nCars, autonomy;
    getToken();
    nCars = atoi(token);
    if (nCars != 0)
    {
        while (getToken() != FAILURE)
        {
            autonomy = atoi(token);
            if (autonomy > newNode->sData->maxAuto)
                newNode->sData->maxAuto = autonomy;
            VehicleInsert(&(newNode->sData->h), autonomy);
        }
        autonomy = atoi(token);
        if (autonomy > newNode->sData->maxAuto)
            newNode->sData->maxAuto = autonomy;
        VehicleInsert(&(newNode->sData->h), autonomy);
    }

    if (*root == NULL)
    {
        newNode->color = BLACK;
        *root = newNode;
    }
    else
    {

        newNode->father = temp;

        if (distance < temp->sData->distance)
        {
            temp->children[LEFT] = newNode;
        }
        else
        {
            temp->children[RIGHT] = newNode;
        }

        StationFixRedRed(root, newNode);
        // recentUsage[recentIndex] = newNode;
        // updateIndex();
    }
    RecalibrateNode(*root, newNode, distance, ADD_STATION);
    return SUCCESS;
}

// demolition of a given station, if not present return FAILURE
short StationDemolish(StationNode **root, int distance)
{

    StationNode *v;
    if (*root == NULL)
    {
        // SITUATION NOT CLEAR
        // WATCH OUT
        return SUCCESS;
    }

    // index = scanRecentUsage(distance);

    v = StationSearch(root, distance);

    /*if (index == FAILURE)
    {

    }
    else
    {
        v = recentUsage[index];
        recentUsage[index] = NULL;
    }*/

    if (v->sData->distance != distance)
    {
        return FAILURE;
    }

    StationDelete(root, v);
    RecalibrateNode(*root, NULL, distance, DEMOLISH_STATION);
    return SUCCESS;
}

// insertion of a vehicle in a certain station, if station not present return FAIL
short VehicleInsertFromStation(StationNode **root, int distance)
{
    // int index, present;
    StationNode *s;

    // index = scanRecentUsage(distance);
    s = StationSearch(root, distance);
    /*if (index == FAILURE)
    {

    }
    else
    {
        s = recentUsage[index];
        present = 1;
    }*/

    if (s->sData->distance != distance)
    {
        return FAILURE;
    }
    /*if(!present)
    {
        recentUsage[recentIndex] = s;
        updateIndex();
    } */
    getToken();
    int autonomy = atoi(token);
    if (autonomy > s->sData->maxAuto)
        s->sData->maxAuto = autonomy;
    short Valid = VehicleInsert(&(s->sData->h), autonomy);
    if (Valid == SUCCESS)
    {
        RecalibrateNode(*root, s, autonomy, ADD_VEHICLE);
    }
    return Valid;
}

// demolition of a vehicle in a certain station, if station or vehicle not present return FAIL
short VehicleDemolishFromStation(StationNode **root, int distance)
{
    // int index, present;
    StationNode *s;

    s = StationSearch(root, distance);

    /*index = scanRecentUsage(distance);

    if (index == FAILURE)
    {

    }
    else
    {
        s = recentUsage[index];
        present = 1;
    }*/

    if (s->sData->distance != distance)
    {
        return FAILURE;
    }
    /*if(!present)
    {
        recentUsage[recentIndex] = s;
        updateIndex();
    }*/
    getToken();
    int autonomy = atoi(token);

    VehicleInOrderWalk(s->sData->h);

    short Valid = VehicleDemolish(&(s->sData->h), autonomy);
    if (Valid == SUCCESS)
    {
        RecalibrateNode(*root, s, autonomy, DEMOLISH_VEHICLE);
    }
    return Valid;
}

void RecalibrateNode(StationNode *root, StationNode *x, int value, RecalType type)
{
    // type depend on the typology of recalibration
    // types:
    //  - 0 Station Added: Need to calculate it's MaxForward and MaxBackward
    //                     and see if this new station is the MaxForward and
    //                     MaxBackward on other stations

    // - 1 Station Removed: recalculate the MaxForward and
    //                    MaxBackward off other stations that had
    //                    the value of the removed station as a value

    // - 2 Vehicle Added: Impact only station with the vehicle, and will
    //                    recalculate the MaxForward and MaxBackward if
    //                    vehicle autonomy is greater than the one already
    //                    present

    // - 3 Vehicle Removed: Impact only station with the vehicle, and will
    //                    recalculate the MaxForward and MaxBackward after
    //                    finding the new maxAuto by launching the VehicleMaximum
    //                    function
    // value can be both distance of a station or a vehicle autonomy
    if (type == ADD_STATION)
    {
        if (x->sData->maxAuto == 0)
        {
            x->sData->maxForward = x->sData->distance;
            x->sData->maxBackward = x->sData->distance;
            return;
        }
        // calculation of the distances forward and backward
        else
        {
            x->sData->maxForward = calculateMaxForward(x);
            x->sData->maxBackward = calculateMaxBackward(x);
            RecalibrateOtherNode(root, value, type);
        }
    }
    else if (type == DEMOLISH_STATION)
    {
        RecalibrateOtherNode(root, value, type);
    }
    else if (type == ADD_VEHICLE)
    {
        if (value == x->sData->maxAuto)
        {
            x->sData->maxForward = calculateMaxForward(x);
            x->sData->maxBackward = calculateMaxBackward(x);
        }
    }
    else if (type == DEMOLISH_VEHICLE)
    {
        if (value == x->sData->maxAuto)
        {
            if(x->sData->h!=NULL)
            {
                VehicleNode *tmp = VehicleMaximum(x->sData->h);
                x->sData->maxAuto = tmp->autonomy;

                if (value != x->sData->maxAuto)
                {
                    x->sData->maxForward = calculateMaxForward(x);
                    x->sData->maxBackward = calculateMaxBackward(x);
                }
            }
            else
            {
                x->sData->maxAuto = -1;
                x->sData->maxBackward = x->sData->distance;
                x->sData->maxBackward = x->sData->distance;
            }
            
        }
    }
}

// find another method because this is horribles
// is O(n)
void RecalibrateOtherNode(StationNode *root, int value, RecalType type)
{
    if (root == NULL)
        return;

    RecalibrateOtherNode(root->children[LEFT], value, type);
    RecalibrateOtherNode(root->children[RIGHT], value, type);

    if (type == ADD_STATION)
    {
        if (root->sData->maxForward < value)
        {
            if (root->sData->distance +
                    root->sData->maxAuto >=
                value)
            {
                root->sData->maxForward = value;
            }
        }
        else if (root->sData->maxBackward > value)
        {
            if (root->sData->distance -
                    root->sData->maxAuto <=
                value)
            {
                root->sData->maxBackward = value;
            }
        }
    }
    else if (type == DEMOLISH_STATION)
    {
        if (root->sData->maxForward == value)
        {
            root->sData->maxForward = calculateMaxForward(root);
        }
        if (root->sData->maxBackward == value)
        {
            root->sData->maxBackward = calculateMaxBackward(root);
        }
    }
}

int calculateMaxForward(StationNode *x)
{
    int fwd = x->sData->distance + x->sData->maxAuto;
    int mFwd = x->sData->distance;
    // calculation of the maxForward for the given Node
    StationNode *tmp = StationSuccessor(x);
    while (tmp != NULL)
    {
        if (tmp->sData->distance <= fwd)
            mFwd = tmp->sData->distance;
        else
            break;

        tmp = StationSuccessor(tmp);
    }

    return mFwd;
}

int calculateMaxBackward(StationNode *x)
{
    int bwd = x->sData->distance - x->sData->maxAuto;

    if (bwd < 0)
        bwd = 0;

    int mBwd = x->sData->distance;

    // calculation of the maxBackward for the given Node
    StationNode *tmp = StationPredecessor(x);
    while (tmp != NULL)
    {
        if (tmp->sData->distance >= bwd)
            mBwd = tmp->sData->distance;
        else
            break;

        tmp = StationPredecessor(tmp);
    }

    return mBwd;
}

Deck *searchPath(StationNode **root, int start, int finish)
{
    StationNode *StartNode = StationSearch(root, start);

    StationNode *FinishNode = StationSearch(root, finish);

    if (StartNode->sData->distance != start ||
        FinishNode->sData->distance != finish)
    {
        return NULL;
    }
    Deck *pathResult = DeckInitializer();

    if (start < finish)
    {
        pathFinderForward(pathResult, FinishNode, StartNode, FORWARD);
    }
    else if (start > finish)
    {
        pathFinderBackward(pathResult, FinishNode, StartNode, BACKWARD);
    }

    return pathResult;
}

// simple solution is working,
// now have to check open_7 that complicate the search
// if one of the node can reach a farther node but is bigger use that

void pathFinderForward(Deck *pathResult, StationNode *Finish, StationNode *Start, short isForward)
{
    //Start < Finish
    // THIS ALGORITHM WORK FROM FINISH TO START
    Deck *canReach = canBeReached(Finish, Start, isForward);
    DeckPush(pathResult, Finish);
    StationNode *station;
    // StationNode *other;
    while ((canReach->head != NULL && pathResult->head != NULL) ||
           (pathResult->head != NULL && pathResult->head->station != Start))
    {
        station = DeckPop(canReach);

        if (station == Start)
        {
            DeckPush(pathResult, station);
            break;
        }
        else if (station != NULL && station->sData->distance < Start->sData->distance)
            continue;

        Deck *stationCanReach = canBeReached(station, Start, isForward);

        if (stationCanReach->length > 0)
        {
            DeckPush(pathResult, station);
            concatDeck(canReach, stationCanReach, isForward);
        }
        else
        {
            DeckDestructor(stationCanReach);
            while (pathResult->length > 0)
                DeckPop(pathResult);
        }

        if (station == NULL)
            DeckPop(pathResult);
        else if (station != NULL &&
                 pathResult->head != NULL &&
                 station->sData->distance > DeckPeek(pathResult)->sData->distance)
        {
            DeckPop(pathResult);
            DeckPush(pathResult, station);
        }
    }
    DeckDestructor(canReach);
}

void pathFinderBackward(Deck *pathResult, StationNode *Finish, StationNode *Start, short isBackward)
{
    //THIS ALGORITH WORK FROM START TO FINISH
    //problem with smallest that can reach a certain node in big execution (above open 101)
    Deck *canReach = canBeReached(Start, Finish, isBackward);
    DeckPush(pathResult, Start);
    StationNode *station = NULL;
    StationNode *stationOld = NULL;
    StationNode *stationPrevious = NULL;
    StationNode *other = NULL;

    while (canReach->head != NULL || (pathResult->head != NULL && pathResult->head->station != Finish))
    {
        station = DeckPop(canReach);
        
        stationOld = station;
        if (station == Finish)
        {
            DeckPush(pathResult, station);
            break;
        }
        else if (station != NULL && station->sData->distance < Finish->sData->distance)
            continue;

        while (canReach->length > 0)
        {
            other = DeckPop(canReach);
            if (other->sData->maxBackward < station->sData->maxBackward)
            {
                station = other;
            }

        }
        if (other != NULL &&
            stationOld != NULL &&
            station->sData->maxBackward <= Finish->sData->distance &&
            stationOld->sData->maxBackward <= Finish->sData->distance &&
            stationOld->sData->distance < station->sData->distance)
        {
            station = stationOld;
        }
        
        Deck *stationCanReach = canBeReached(station, Finish, isBackward);
        // TODO SEE IF LENGTH IS BETTER THAN WATCHING THE POINTERS
        if (stationCanReach->length > 0)
        {   
            if (stationPrevious != NULL &&
            stationPrevious != DeckPeek(pathResult) &&
            stationPrevious->sData->maxBackward <= station->sData->distance &&
            !(stationPrevious->sData->distance <= Finish->sData->distance))
                
            {
                DeckPop(pathResult);
                DeckPush(pathResult, stationPrevious);
            }

            DeckPush(pathResult, station);
            //DeckPush(canReach, station);
            concatDeck(canReach, stationCanReach, isBackward);
        }
        else
        {
            DeckDestructor(stationCanReach);
        }

        if (station == NULL)
            DeckPop(pathResult);
        
        stationPrevious = stationOld;
    }
    DeckDestructor(canReach);
}

Deck *canBeReached(StationNode *station, StationNode *limit, short isForward)
{
    Deck *canReach = DeckInitializer();
    if (station == NULL)
        return canReach;

    if (isForward)
    {
        StationNode *predecessor;
        predecessor = StationPredecessor(station);

        while (predecessor != NULL)
        {
            if (predecessor->sData->maxForward >=
                station->sData->distance)
            {
                DeckPush(canReach, predecessor);
            }
            else if (predecessor->sData->distance <=
                     limit->sData->distance)
                break;
            predecessor = StationPredecessor(predecessor);
        }
    }
    else
    {
        /*StationNode *successor = StationSuccessor(station);
        while (successor != NULL)
        {
            if (successor->sData->maxBackward <=
                station->sData->distance)
            {
                DeckPush(canReach, successor);
            }
            else if (successor->sData->distance >=
                     limit->sData->distance)
                break;
            successor = StationSuccessor(successor);
        }*/
        StationNode *predecessor;
        predecessor = StationPredecessor(station);

        while (predecessor != NULL)
        {
            if (station->sData->maxBackward <=
                predecessor->sData->distance)
            {
                DeckPush(canReach, predecessor);
            }
            else if (predecessor->sData->distance <=
                     limit->sData->distance)
                break;
            predecessor = StationPredecessor(predecessor);
        }
    }

    return canReach;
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
        if (recentUsage[i] != NULL && recentUsage[i]->sData->distance == value)
        {
            return i;
        }
    }
    return FAILURE;
}

// function that generate the token (substring)
int getToken()
{
    int len = strlen(str);
    int i;
    for (i = 0; tokenIndex < len; i++, tokenIndex++)
    {
        if (str[tokenIndex] == DELIMETER)
        {
            token[i] = '\0';
            tokenIndex++;
            break;
        }
        else
            token[i] = str[tokenIndex];
    }
    if (tokenIndex >= len)
    {
        token[i] = '\0';
        return FAILURE;
    }
    else
        return SUCCESS;
}
//////////////////////////////////////////////////////////////////////////////////
// Deck FUNCTIONS
//////////////////////////////////////////////////////////////////////////////////

DeckNode *DeckCreateNode(StationNode *station)
{
    DeckNode *node = malloc(sizeof(DeckNode));

    node->station = station;
    node->next = NULL;
    node->previous = NULL;
    return node;
}

void DeckDeleteNode(DeckNode *node)
{
    if (node == NULL)
        return;

    node->station = NULL;
    node->next = NULL;
    node->previous = NULL;

    free(node);
}

Deck *DeckInitializer()
{
    Deck *newDeck = malloc(sizeof(Deck));

    newDeck->head = NULL;
    newDeck->tail = NULL;

    newDeck->length = 0;

    return newDeck;
}

void DeckDestructor(Deck *deck)
{
    if (deck == NULL)
        return;

    DeckNode *tmp;
    while (deck->head != NULL)
    {
        tmp = deck->head;
        deck->head = deck->head->next;
        DeckDeleteNode(tmp);
    }

    deck->length = 0;
    deck->head = NULL;
    deck->tail = NULL;

    free(deck);
}

void DeckPush(Deck *deck, StationNode *station)
{
    if (station == NULL)
        return;

    DeckNode *newNode = DeckCreateNode(station);
    newNode->next = deck->head;
    newNode->previous = NULL;

    if (deck->head == NULL)
        deck->tail = newNode;

    if (deck->head != NULL)
        deck->head->previous = newNode;

    

    deck->head = newNode;
    deck->length += 1;
}

void DeckEnqueue(Deck *deck, StationNode *station)
{
    if (station == NULL)
        return;

    DeckNode *newNode = DeckCreateNode(station);
    newNode->previous = deck->tail;
    newNode->next = NULL;
    if (deck->tail != NULL)
        deck->tail->next = newNode;

    if (deck->tail == NULL)
        deck->head = newNode;

    deck->tail = newNode;
    deck->length += 1;
}

StationNode *DeckPop(Deck *deck)
{
    if (deck->head == NULL)
    {
        return NULL;
    }

    DeckNode *tmp;
    tmp = deck->head;
    StationNode *val = tmp->station;

    deck->head = deck->head->next;

    if (deck->head != NULL)
        deck->head->previous = NULL;

    DeckDeleteNode(tmp);
    deck->length -= 1;
    return val;
}

StationNode *DeckPeek(Deck *deck)
{
    if (deck->head == NULL)
        return NULL;

    return deck->head->station;
}

StationNode *DeckDequeue(Deck *deck)
{
    if (deck->tail == NULL)
        return NULL;

    DeckNode *tmp;
    tmp = deck->tail;
    StationNode *val = tmp->station;
    deck->tail = tmp->previous;

    DeckDeleteNode(tmp);
    if (deck->tail == NULL)
        deck->head = NULL;
    return val;
}

void concatDeck(Deck *principal, Deck *toConcat, short isForward)
{
    StationNode *val;
    if (toConcat->length > 1)
    {
        if (isForward)
        {
            while (toConcat->tail != NULL)
            {
                val = DeckDequeue(toConcat);
                DeckPush(principal, val);
            }
        }
        else
        {
            while (toConcat->head != NULL)
            {
                val = DeckDequeue(toConcat);
                DeckPush(principal, val);
            }
        }
    }
    else
    {
        val = DeckPop(toConcat);
        DeckPush(principal, val);
    }

    DeckDestructor(toConcat);
}
//////////////////////////////////////////////////////////////////////////////////
// Vehicle RaB FUNCTIONS
//////////////////////////////////////////////////////////////////////////////////

// creation of a node
VehicleNode *VehicleCreateNode(int dist)
{
    VehicleNode *newnode;
    newnode = (VehicleNode *)malloc(sizeof(VehicleNode));
    newnode->autonomy = dist;
    newnode->color = RED;
    newnode->children[LEFT] = NULL;
    newnode->children[RIGHT] = NULL;
    newnode->father = NULL;

    return newnode;
}

VehicleNode *VehicleUncleNode(VehicleNode *x)
{
    // If no father or grandfather, then no uncle
    if (x->father == NULL || x->father->father == NULL)
        return NULL;

    if (VehicleIsOnLeft(x->father))
        // uncle on right
        return x->father->father->children[RIGHT];
    else
        // uncle on left
        return x->father->father->children[LEFT];
}

short VehicleIsOnLeft(VehicleNode *x)
{
    return (x == x->father->children[LEFT]);
}

VehicleNode *VehicleSiblingNode(VehicleNode *x)
{
    // siblingNode null if no parent
    if (x->father == NULL)
        return NULL;

    if (VehicleIsOnLeft(x))
        return x->father->children[RIGHT];

    return x->father->children[LEFT];
}

// moves node down and moves given node in its place
void VehicleMoveDown(VehicleNode *x, VehicleNode *nParent)
{
    if (x->father != NULL)
    {
        if (VehicleIsOnLeft(x))
        {
            x->father->children[LEFT] = nParent;
        }
        else
        {
            x->father->children[RIGHT] = nParent;
        }
    }
    nParent->father = x->father;
    x->father = nParent;
}

short VehicleHasRedChild(VehicleNode *x)
{
    return (x->children[LEFT] != NULL && x->children[LEFT]->color == RED) ||
           (x->children[RIGHT] != NULL && x->children[RIGHT]->color == RED);
}

void VehicleLeftRotate(VehicleNode **root, VehicleNode *x)
{
    // new parent will be node's right child
    VehicleNode *nParent = x->children[RIGHT];

    // update root if current node is root
    if (x == *root)
        *root = nParent;

    VehicleMoveDown(x, nParent);

    // connect x with new parent's left element
    x->children[RIGHT] = nParent->children[LEFT];
    // connect new parent's left element with node
    // if it is not null
    if (nParent->children[LEFT] != NULL)
        nParent->children[LEFT]->father = x;

    // connect new parent with x
    nParent->children[LEFT] = x;
}

void VehicleRightRotate(VehicleNode **root, VehicleNode *x)
{
    // new parent will be node's left child
    VehicleNode *nParent = x->children[LEFT];

    // update root if current node is root
    if (x == *root)
        *root = nParent;

    VehicleMoveDown(x, nParent);

    // connect x with new parent's right element
    x->children[LEFT] = nParent->children[RIGHT];
    // connect new parent's right element with node
    // if it is not null
    if (nParent->children[RIGHT] != NULL)
        nParent->children[RIGHT]->father = x;

    // connect new parent with x
    nParent->children[RIGHT] = x;
}

void VehicleSwapColors(VehicleNode *x1, VehicleNode *x2)
{
    Color temp;
    temp = x1->color;
    x1->color = x2->color;
    x2->color = temp;
}

void VehicleSwapValues(VehicleNode *u, VehicleNode *v)
{
    int temp;
    temp = u->autonomy;
    u->autonomy = v->autonomy;
    v->autonomy = temp;
}

// fix red red at given node
void VehicleFixRedRed(VehicleNode **root, VehicleNode *x)
{
    // if x is root color it black and return
    if (x == *root)
    {
        x->color = BLACK;
        return;
    }

    // initialize parent, grandparent, uncle
    VehicleNode *father = x->father;
    VehicleNode *grandfather = father->father;
    VehicleNode *uncle = VehicleUncleNode(x);

    if (father->color != BLACK)
    {
        if (uncle != NULL && uncle->color == RED)
        {
            // uncle red, perform recoloring and recurse
            father->color = BLACK;
            uncle->color = BLACK;
            grandfather->color = RED;
            VehicleFixRedRed(root, grandfather);
        }
        else
        {
            // Else perform LR, LL, RL, RR
            if (VehicleIsOnLeft(father))
            {
                if (VehicleIsOnLeft(x))
                {
                    // for left right
                    VehicleSwapColors(father, grandfather);
                }
                else
                {
                    VehicleLeftRotate(root, father);
                    VehicleSwapColors(x, grandfather);
                }
                // for left left and left right
                VehicleRightRotate(root, grandfather);
            }
            else
            {
                if (VehicleIsOnLeft(x))
                {
                    // for right left
                    VehicleRightRotate(root, father);
                    VehicleSwapColors(x, grandfather);
                }
                else
                {
                    VehicleSwapColors(father, grandfather);
                }

                // for right right and right left
                VehicleLeftRotate(root, grandfather);
            }
        }
    }
}

// find node that do not have a left child
// in the subtree of the given node
VehicleNode *VehicleSuccessor(VehicleNode *x)
{
    VehicleNode *temp = x;

    while (temp->children[LEFT] != NULL)
        temp = temp->children[LEFT];

    return temp;
}

// find node that replaces a deleted node in BST
VehicleNode *VehicleReplace(VehicleNode *x)
{
    // when node have 2 children
    if (x->children[LEFT] != NULL && x->children[RIGHT] != NULL)
        return VehicleSuccessor(x->children[RIGHT]);

    // when leaf
    if (x->children[LEFT] == NULL && x->children[RIGHT] == NULL)
        return NULL;

    // when single child
    if (x->children[LEFT] != NULL)
        return x->children[LEFT];
    else
        return x->children[RIGHT];
}

// deletes the given node
void VehicleDelete(VehicleNode **root, VehicleNode *v)
{
    VehicleNode *u = VehicleReplace(v);

    // True when u and v are both black
    short uvBlack = ((u == NULL || u->color == BLACK) && (v->color == BLACK));
    VehicleNode *father = v->father;

    if (u == NULL)
    {
        // u is NULL therefore v is leaf
        if (v == *root)
        {
            // v is root, making root null
            *root = NULL;
        }
        else
        {
            if (uvBlack)
            {
                // u and v both black
                // v is leaf, fix double black at v
                VehicleFixDoubleBlack(root, v);
            }
            else
            {
                // u or v is red
                if (VehicleSiblingNode(v) != NULL)
                    // sibling is not null, make it red"
                    VehicleSiblingNode(v)->color = RED;
            }

            // delete v from the tree
            if (VehicleIsOnLeft(v))
            {
                father->children[LEFT] = NULL;
            }
            else
            {
                father->children[RIGHT] = NULL;
            }
        }
        // launch deallocate v
        // delete v;
        free(v);
        return;
    }

    if (v->children[LEFT] == NULL || v->children[RIGHT] == NULL)
    {
        // v has 1 child
        if (v == *root)
        {
            // v is root, assign the value of u to v, and delete u
            v->autonomy = u->autonomy;
            v->children[LEFT] = v->children[RIGHT] = NULL;

            // launch deallocate u
            // delete u;
            free(u);
        }
        else
        {
            // Detach v from tree and move u up
            if (VehicleIsOnLeft(v))
            {
                father->children[LEFT] = u;
            }
            else
            {
                father->children[RIGHT] = u;
            }
            // launch deallocate v
            // delete v;
            free(v);
            u->father = father;
            if (uvBlack)
            {
                // u and v both black, fix double black at u
                VehicleFixDoubleBlack(root, u);
            }
            else
            {
                // u or v red, color u black
                u->color = BLACK;
            }
        }
        return;
    }

    // v has 2 children, swap values with successor and recurse
    VehicleSwapValues(u, v);
    VehicleDelete(root, u);
}

void VehicleFixDoubleBlack(VehicleNode **root, VehicleNode *x)
{
    if (x == *root)
        // Reached root
        return;

    VehicleNode *sibling = VehicleSiblingNode(x);
    VehicleNode *father = x->father;

    if (sibling == NULL)
    {
        // No sibling, double black pushed up
        VehicleFixDoubleBlack(root, father);
    }
    else
    {
        if (sibling->color == RED)
        {
            // Sibling red
            father->color = RED;
            sibling->color = BLACK;
            if (VehicleIsOnLeft(sibling))
            {
                // left case
                VehicleRightRotate(root, father);
            }
            else
            {
                // right case
                VehicleLeftRotate(root, father);
            }
            VehicleFixDoubleBlack(root, x);
        }
        else
        {
            // Sibling black
            if (VehicleHasRedChild(sibling))
            {
                // at least 1 red children
                if (sibling->children[LEFT] != NULL && sibling->children[LEFT]->color == RED)
                {
                    if (VehicleIsOnLeft(sibling))
                    {
                        // left left
                        sibling->children[LEFT]->color = sibling->color;
                        sibling->color = father->color;
                        VehicleRightRotate(root, father);
                    }
                    else
                    {
                        // right left
                        sibling->children[LEFT]->color = father->color;
                        VehicleRightRotate(root, sibling);
                        VehicleLeftRotate(root, father);
                    }
                }
                else
                {
                    if (VehicleIsOnLeft(sibling))
                    {
                        // left right
                        sibling->children[RIGHT]->color = father->color;
                        VehicleLeftRotate(root, sibling);
                        VehicleRightRotate(root, father);
                    }
                    else
                    {
                        // right right
                        sibling->children[RIGHT]->color = sibling->color;
                        sibling->color = father->color;
                        VehicleLeftRotate(root, father);
                    }
                }
                father->color = BLACK;
            }
            else
            {
                // 2 black children
                sibling->color = RED;
                if (father->color == BLACK)
                    VehicleFixDoubleBlack(root, father);
                else
                    father->color = BLACK;
            }
        }
    }
}

VehicleNode *VehicleSearchForInsert(VehicleNode **root, int value)
{
    VehicleNode *temp = *root;
    while (temp != NULL)
    {
        if (value < temp->autonomy)
        {
            if (temp->children[LEFT] == NULL)
                break;
            else
                temp = temp->children[LEFT];
        }
        else
        {
            if (temp->children[RIGHT] == NULL)
                break;
            else
                temp = temp->children[RIGHT];
        }
    }

    return temp;
}

VehicleNode *VehicleSearchForDemolish(VehicleNode **root, int value)
{
    VehicleNode *temp = *root;
    while (temp != NULL)
    {
        if (value < temp->autonomy)
        {
            if (temp->children[LEFT] == NULL)
                break;
            else
                temp = temp->children[LEFT];
        }
        else if (value == temp->autonomy)
        {
            break;
        }
        else
        {
            if (temp->children[RIGHT] == NULL)
                break;
            else
                temp = temp->children[RIGHT];
        }
    }

    return temp;
}

short VehicleInsert(VehicleNode **root, int n)
{
    VehicleNode *newNode = VehicleCreateNode(n);
    if (*root == NULL)
    {
        newNode->color = BLACK;
        *root = newNode;
        return SUCCESS;
    }
    else
    {
        VehicleNode *temp = VehicleSearchForInsert(root, n);

        /*if (temp->autonomy == n)
            return FAILURE;*/

        newNode->father = temp;

        if (n < temp->autonomy)
        {
            temp->children[LEFT] = newNode;
        }
        else
        {
            temp->children[RIGHT] = newNode;
        }

        VehicleFixRedRed(root, newNode);
        return SUCCESS;
    }
}

short VehicleDemolish(VehicleNode **root, int autonomy)
{
    if (*root == NULL)
    {
        return SUCCESS;
    }

    VehicleNode *v = VehicleSearchForDemolish(root, autonomy);

    if (v->autonomy != autonomy)
    {
        return FAILURE;
    }

    VehicleDelete(root, v);
    return SUCCESS;
}

void VehicleInOrderWalk(VehicleNode *x)
{
    if (x != NULL)
    {
        VehicleInOrderWalk(x->children[LEFT]);
        printf("%d ", x->autonomy);
        VehicleInOrderWalk(x->children[RIGHT]);
    }
}

VehicleNode *VehicleMaximum(VehicleNode *x)
{
    while (x->children[RIGHT] != NULL)
    {
        x = x->children[RIGHT];
    }
    return x;
}

VehicleNode *VehicleMinimum(VehicleNode *x)
{
    while (x->children[LEFT] != NULL)
    {
        x = x->children[LEFT];
    }
    return x;
}

void VehicleDeleteAll(VehicleNode **root)
{
    if (*root != NULL)
    {
        VehicleDeleteAll(&(*root)->children[LEFT]);
        VehicleDeleteAll(&(*root)->children[RIGHT]);

        (*root)->children[LEFT] = NULL;
        (*root)->children[RIGHT] = NULL;
        (*root)->father = NULL;
        free(*root);
    }
}

//////////////////////////////////////////////////////////////////////////////////
// STATION RaB FUNCTIONS
//////////////////////////////////////////////////////////////////////////////////

// creation of a node
StationNode *StationCreateNode(int dist)
{
    StationNode *newnode;
    newnode = (StationNode *)malloc(sizeof(StationNode));
    // newnode->distance = dist;
    newnode->color = RED;
    newnode->sData = (StationData *)malloc(sizeof(StationData));
    newnode->sData->h = NULL;
    newnode->sData->maxForward = 0;
    newnode->sData->maxBackward = 0;
    newnode->sData->maxAuto = -1;
    newnode->sData->distance = dist;
    newnode->children[LEFT] = NULL;
    newnode->children[RIGHT] = NULL;
    newnode->father = NULL;

    return newnode;
}

StationNode *StationUncleNode(StationNode *x)
{
    // If no father or grandfather, then no uncle
    if (x->father == NULL || x->father->father == NULL)
        return NULL;

    if (StationIsOnLeft(x->father))
        // uncle on right
        return x->father->father->children[RIGHT];
    else
        // uncle on left
        return x->father->father->children[LEFT];
}

short StationIsOnLeft(StationNode *x)
{
    return x == x->father->children[LEFT];
}

StationNode *StationSiblingNode(StationNode *x)
{
    // StationSiblingNode null if no parent
    if (x->father == NULL)
        return NULL;

    if (StationIsOnLeft(x))
        return x->father->children[RIGHT];

    return x->father->children[LEFT];
}

// moves node down and moves given node in its place
void StationMoveDown(StationNode *x, StationNode *nParent)
{
    if (x->father != NULL)
    {
        if (StationIsOnLeft(x))
        {
            x->father->children[LEFT] = nParent;
        }
        else
        {
            x->father->children[RIGHT] = nParent;
        }
    }
    nParent->father = x->father;
    x->father = nParent;
}

short StationHasRedChild(StationNode *x)
{
    return (x->children[LEFT] != NULL && x->children[LEFT]->color == RED) ||
           (x->children[RIGHT] != NULL && x->children[RIGHT]->color == RED);
}

void StationLeftRotate(StationNode **root, StationNode *x)
{
    // new parent will be node's right child
    StationNode *nParent = x->children[RIGHT];

    // update root if current node is root
    if (x == *root)
        *root = nParent;

    StationMoveDown(x, nParent);

    // connect x with new parent's left element
    x->children[RIGHT] = nParent->children[LEFT];
    // connect new parent's left element with node
    // if it is not null
    if (nParent->children[LEFT] != NULL)
        nParent->children[LEFT]->father = x;

    // connect new parent with x
    nParent->children[LEFT] = x;
}

void StationRightRotate(StationNode **root, StationNode *x)
{
    // new parent will be node's left child
    StationNode *nParent = x->children[LEFT];

    // update root if current node is root
    if (x == *root)
        *root = nParent;

    StationMoveDown(x, nParent);

    // connect x with new parent's right element
    x->children[LEFT] = nParent->children[RIGHT];
    // connect new parent's right element with node
    // if it is not null
    if (nParent->children[RIGHT] != NULL)
        nParent->children[RIGHT]->father = x;

    // connect new parent with x
    nParent->children[RIGHT] = x;
}

void StationSwapColors(StationNode *x1, StationNode *x2)
{
    Color temp;
    temp = x1->color;
    x1->color = x2->color;
    x2->color = temp;
}

void StationSwapValues(StationNode *u, StationNode *v)
{
    // TODO IF YOU WHAT TO USE RECENTLY USED VECTOR
    // THEN YOU HAVE TO CHECK IF THIS TWO ARE PRESENT
    // AND IF THEY ARE PRESENT AFTER THE SWAP CHANGE
    // THE ADDRESSES IN THE ARRAY

    StationData *tmp;
    tmp = u->sData;
    u->sData = v->sData;
    v->sData = tmp;
}

// fix red red at given node
void StationFixRedRed(StationNode **root, StationNode *x)
{
    // if x is root color it black and return
    if (x == *root)
    {
        x->color = BLACK;
        return;
    }

    // initialize parent, grandparent, uncle
    StationNode *father = x->father;
    StationNode *grandfather = father->father;
    StationNode *uncle = StationUncleNode(x);

    if (father->color != BLACK)
    {
        if (uncle != NULL && uncle->color == RED)
        {
            // uncle red, perform recoloring and recurse
            father->color = BLACK;
            uncle->color = BLACK;
            grandfather->color = RED;
            StationFixRedRed(root, grandfather);
        }
        else
        {
            // Else perform LR, LL, RL, RR
            if (StationIsOnLeft(father))
            {
                if (StationIsOnLeft(x))
                {
                    // for left right
                    StationSwapColors(father, grandfather);
                }
                else
                {
                    StationLeftRotate(root, father);
                    StationSwapColors(x, grandfather);
                }
                // for left left and left right
                StationRightRotate(root, grandfather);
            }
            else
            {
                if (StationIsOnLeft(x))
                {
                    // for right left
                    StationRightRotate(root, father);
                    StationSwapColors(x, grandfather);
                }
                else
                {
                    StationSwapColors(father, grandfather);
                }

                // for right right and right left
                StationLeftRotate(root, grandfather);
            }
        }
    }
}

StationNode *StationPredecessor(StationNode *x)
{
    if (x->children[LEFT] != NULL)
    {
        return StationMaximum(x->children[LEFT]);
    }
    StationNode *y = x->father;
    while (y != NULL && x == y->children[LEFT])
    {
        x = y;
        y = y->father;
    }
    return y;
}

StationNode *StationSuccessor(StationNode *x)
{
    if (x->children[RIGHT] != NULL)
    {
        return StationMinimum(x->children[RIGHT]);
    }
    StationNode *y = x->father;
    while (y != NULL && x == y->children[RIGHT])
    {
        x = y;
        y = y->father;
    }
    return y;
}

// find node that replaces a deleted node in BST
StationNode *StationReplace(StationNode *x)
{
    // when node have 2 children
    if (x->children[LEFT] != NULL && x->children[RIGHT] != NULL)
        // return StationPredecessor(x->children[RIGHT]);
        return StationMinimum(x->children[RIGHT]);

    // when leaf
    if (x->children[LEFT] == NULL && x->children[RIGHT] == NULL)
        return NULL;

    // when single child
    if (x->children[LEFT] != NULL)
        return x->children[LEFT];
    else
        return x->children[RIGHT];
}

// deletes the given node
void StationDelete(StationNode **root, StationNode *v)
{
    StationNode *u = StationReplace(v);

    // True when u and v are both black
    short uvBlack = ((u == NULL || u->color == BLACK) && (v->color == BLACK));
    StationNode *father = v->father;

    if (u == NULL)
    {
        // u is NULL therefore v is leaf
        if (v == *root)
        {
            // v is root, making root null
            *root = NULL;
        }
        else
        {
            if (uvBlack)
            {
                // u and v both black
                // v is leaf, fix double black at v
                StationFixDoubleBlack(root, v);
            }
            else
            {
                // u or v is red
                if (StationSiblingNode(v) != NULL)
                    // sibling is not null, make it red"
                    StationSiblingNode(v)->color = RED;
            }

            // delete v from the tree
            if (StationIsOnLeft(v))
            {
                father->children[LEFT] = NULL;
            }
            else
            {
                father->children[RIGHT] = NULL;
            }
        }
        // launch deallocate v
        // delete v;
        StationDeallocateNode(v);
        // free(v);
        return;
    }

    if (v->children[LEFT] == NULL || v->children[RIGHT] == NULL)
    {
        // v has 1 child
        if (v == *root)
        {
            // v is root, assign the value of u to v, and delete u
            v->sData->distance = u->sData->distance;
            v->children[LEFT] = v->children[RIGHT] = NULL;

            // launch deallocate u
            // delete u;
            StationDeallocateNode(u);
            // free(u);
        }
        else
        {
            // Detach v from tree and move u up
            if (StationIsOnLeft(v))
            {
                father->children[LEFT] = u;
            }
            else
            {
                father->children[RIGHT] = u;
            }
            // launch deallocate v
            // delete v;
            StationDeallocateNode(v);
            // free(v);
            u->father = father;
            if (uvBlack)
            {
                // u and v both black, fix double black at u
                StationFixDoubleBlack(root, u);
            }
            else
            {
                // u or v red, color u black
                u->color = BLACK;
            }
        }
        return;
    }

    // v has 2 children, swap values with StationPredecessor and recurse
    StationSwapValues(u, v);
    StationDelete(root, u);
}

void StationFixDoubleBlack(StationNode **root, StationNode *x)
{
    if (x == *root)
        // Reached root
        return;

    StationNode *sibling = StationSiblingNode(x);
    StationNode *father = x->father;

    if (sibling == NULL)
    {
        // No sibling, double black pushed up
        StationFixDoubleBlack(root, father);
    }
    else
    {
        if (sibling->color == RED)
        {
            // Sibling red
            father->color = RED;
            sibling->color = BLACK;
            if (StationIsOnLeft(sibling))
            {
                // left case
                StationRightRotate(root, father);
            }
            else
            {
                // right case
                StationLeftRotate(root, father);
            }
            StationFixDoubleBlack(root, x);
        }
        else
        {
            // Sibling black
            if (StationHasRedChild(sibling))
            {
                // at least 1 red children
                if (sibling->children[LEFT] != NULL && sibling->children[LEFT]->color == RED)
                {
                    if (StationIsOnLeft(sibling))
                    {
                        // left left
                        sibling->children[LEFT]->color = sibling->color;
                        sibling->color = father->color;
                        StationRightRotate(root, father);
                    }
                    else
                    {
                        // right left
                        sibling->children[LEFT]->color = father->color;
                        StationRightRotate(root, sibling);
                        StationLeftRotate(root, father);
                    }
                }
                else
                {
                    if (StationIsOnLeft(sibling))
                    {
                        // left right
                        sibling->children[RIGHT]->color = father->color;
                        StationLeftRotate(root, sibling);
                        StationRightRotate(root, father);
                    }
                    else
                    {
                        // right right
                        sibling->children[RIGHT]->color = sibling->color;
                        sibling->color = father->color;
                        StationLeftRotate(root, father);
                    }
                }
                father->color = BLACK;
            }
            else
            {
                // 2 black children
                sibling->color = RED;
                if (father->color == BLACK)
                    StationFixDoubleBlack(root, father);
                else
                    father->color = BLACK;
            }
        }
    }
}

StationNode *StationSearch(StationNode **root, int value)
{
    StationNode *temp = *root;
    while (temp != NULL)
    {
        if (value < temp->sData->distance)
        {
            if (temp->children[LEFT] == NULL)
                break;
            else
                temp = temp->children[LEFT];
        }
        else if (value == temp->sData->distance)
        {
            break;
        }
        else
        {
            if (temp->children[RIGHT] == NULL)
                break;
            else
                temp = temp->children[RIGHT];
        }
    }

    return temp;
}

void StationInOrderWalk(StationNode *x)
{
    if (x != NULL)
    {
        StationInOrderWalk(x->children[LEFT]);
        printf("%d %d %d %d\n", x->sData->distance, x->sData->maxAuto, x->sData->maxForward, x->sData->maxBackward);
        StationInOrderWalk(x->children[RIGHT]);
    }
}

StationNode *StationMaximum(StationNode *x)
{
    while (x->children[RIGHT] != NULL)
    {
        x = x->children[RIGHT];
    }
    return x;
}

StationNode *StationMinimum(StationNode *x)
{
    while (x->children[LEFT] != NULL)
    {
        x = x->children[LEFT];
    }
    return x;
}

void StationDeallocateNode(StationNode *x)
{
    if (x->sData->h != NULL)
    {
        VehicleDeleteAll(&(x->sData->h));
    }
    x->children[RIGHT] = NULL;
    x->children[LEFT] = NULL;
    x->father = NULL;
    free(x->sData);
    free(x);
}

void DeallocateRoot(StationNode **root)
{
    if ((*root)->sData->h != NULL)
    {
        VehicleDeleteAll(&((*root)->sData->h));
    }
    (*root)->sData->h = NULL;
    (*root)->sData->maxAuto = 0;
    (*root)->sData->maxBackward = 0;
    (*root)->sData->maxForward = 0;
    (*root)->children[RIGHT] = NULL;
    (*root)->children[LEFT] = NULL;
    (*root)->father = NULL;
    free((*root)->sData);
    free(*root);
}

// TODO ELIMINATE THE DATA
// WATCH OUT TO THE ROOT OF
// THE VEHICLES
void StationDeleteAll(StationNode **root)
{
    if (*root != NULL)
    {
        StationDeleteAll(&(*root)->children[LEFT]);
        StationDeleteAll(&(*root)->children[RIGHT]);

        DeallocateRoot(root);
    }
}
