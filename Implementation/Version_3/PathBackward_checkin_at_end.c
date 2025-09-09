

void pathFinderBackward(Deck *pathResult, StationNode *Finish, StationNode *Start, short isBackward)
{
    Deck *canTravel = NULL;
    Deck *nextCanTravel = NULL;
    Deck *smallerStation = DeckInitializer();
    StationNode *CurrStation, *tmp, *NextStation, *resultHead;
    StationNode *PreviousStation;
    int DeckLen, counter;
    NextStation = NULL;
    DeckPush(pathResult, Start);
    canTravel = canTravelTo(Start, Finish, isBackward);

    // not sure this condition are good
    while (pathResult->head != NULL &&
           pathResult->head->station != Finish)
    {
        CurrStation = DeckPop(canTravel);
        // if CurrStation == NULL no path available
        if (CurrStation == NULL)
        {
            DeckPop(pathResult);
        }
        else if (CurrStation == Finish)
        {
            DeckPush(pathResult, CurrStation);
            continue;
        }
        else if (CurrStation->sData->distance < Finish->sData->distance ||
                 CurrStation->sData->maxAuto == FAILURE)
            continue;
        

        tmp = NULL;
        while (canTravel->length > 0)
        {
            tmp = DeckPop(canTravel);

            //understand how to check previous node in current position
            /*if (NextStation!= NULL &&
                tmp->sData->distance < NextStation->sData->distance)
            {
                
            }*/

            if (tmp->sData->distance - tmp->sData->maxAuto <
                CurrStation->sData->distance - CurrStation->sData->maxAuto)
            {
                DeckPush(smallerStation, CurrStation);
                CurrStation = tmp;
            }
        }
        if (CurrStation == Finish)
        {
            DeckPush(pathResult, CurrStation);
            continue;
        }

        nextCanTravel = canTravelTo(CurrStation, Finish, isBackward);
        NextStation = NULL;
        tmp = NULL;
        if (nextCanTravel->length > 0)
        {
            NextStation = DeckPop(nextCanTravel);
            DeckLen = nextCanTravel->length;
            DeckEnqueue(nextCanTravel, NextStation);
            if (NextStation != Finish)
            {
                for (counter = 0; counter < DeckLen; counter++)
                {
                    tmp = DeckPop(nextCanTravel);
                    if (tmp == Finish)
                    {
                        NextStation = tmp;
                    }
                    else if (NextStation != Finish &&
                             tmp->sData->distance - tmp->sData->maxAuto <
                                 NextStation->sData->distance - NextStation->sData->maxAuto)
                    {
                        NextStation = tmp;
                    }
                    DeckEnqueue(nextCanTravel, tmp);
                }
            }
        }
        tmp = NULL;
        while (smallerStation->length > 0 && NextStation != NULL)
        {
            tmp = DeckPop(smallerStation);
            if (tmp->sData->distance - tmp->sData->maxAuto <=
                NextStation->sData->distance)
            {
                CurrStation = tmp;
            }
        }
        concatDeck(canTravel, nextCanTravel, isBackward);
        if (canTravel->length > 0)
        {
            // checking if current pathResult head can reach CurrStation
            // TODO CHECK EVEN PREDECESSOR (FIND A WAY TO SAVE NUMBER OF 
            // SMALLERSTATION IN A VARIABLE TO CALL STATIONPRECEDESSOR ONLY 
            // FOR THAT AMOUNT OF STATION)
            // there is a problem with this configuration
            resultHead = DeckPeek(pathResult);
            if (resultHead != NULL &&
                resultHead->sData->distance - resultHead->sData->maxAuto >
                    CurrStation->sData->distance)
            {
                DeckPop(pathResult);
                while (resultHead != NULL &&
                       resultHead->sData->distance - resultHead->sData->maxAuto >
                           CurrStation->sData->distance)
                {
                    resultHead = StationSuccessor(resultHead);
                }
                DeckPush(pathResult, resultHead);
            }

            DeckPush(pathResult, CurrStation);
        }
    }

    if (pathResult->head!= NULL && pathResult->tail != NULL &&
        pathResult->head->station == Finish && pathResult->tail->station == Start &&
        pathResult->length>2)
    {

        PreviousStation = DeckDequeue(pathResult);
        DeckPush(pathResult, PreviousStation);
        CurrStation = DeckDequeue(pathResult);
        NextStation = DeckDequeue(pathResult);
        tmp = StationPredecessor(CurrStation);
        while (CurrStation!= Finish || CurrStation != NULL)
        {
            
            if (CurrStation != NULL && PreviousStation != NULL && tmp != NULL &&
                PreviousStation->sData->distance - PreviousStation->sData->maxAuto <=
            tmp->sData->distance)
            {
                if (tmp->sData->distance - tmp->sData->maxAuto <= 
                    NextStation->sData->distance)
                {
                    CurrStation = tmp;
                }
                tmp = StationPredecessor(tmp);
            }
            else
            {
                // /DeckPush(pathResult, NextStation);
                DeckPush(pathResult, CurrStation);
                

                PreviousStation = CurrStation;
                CurrStation = NextStation;
                NextStation = DeckDequeue(pathResult);
                tmp = StationPredecessor(CurrStation);
            }
        }
        DeckPush(pathResult, CurrStation);
    }



    DeckDestructor(canTravel);
    DeckDestructor(smallerStation);
    //check if there are smaller station that can reach the node present in the pathDeck
    //by taking the previous node and his distance - maxAuto ad traveling with the predecessor
    //of the current 
}