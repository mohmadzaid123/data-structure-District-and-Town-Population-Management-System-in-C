#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* Mohammmad Ibrahim Ahmed Zaid
 * 1221265
 * sec:3
 */
struct district
{
    char name[50];
    struct town* townsOFDistrict;
    int totalPopulation;
    struct district* Next;
    struct district* pre;
};

struct town
{
    char name[50];
    int population;
    struct town* next;
    struct town* pre;
};


struct town  *MakeEmptyTown(struct town* L){


    L = (struct town*)malloc(sizeof(struct town));

    if(L == NULL)
        printf("Out of memory!\n");

    L->next = NULL;
    L->pre=NULL;
    L->population=0;

    return L;
}

struct district* MakeEmptyDistrict(struct district* L){


    L = (struct district*)malloc(sizeof(struct district));

    if(L == NULL)
        printf("Out of memory!\n");

    L->Next = NULL;
    L->pre=NULL;
    L->townsOFDistrict = MakeEmptyTown(NULL);
    L->totalPopulation =0;
    return L;

}


int IsEmptyDistrict(struct district* L) {
    return L->Next == NULL;
}
int IsEmptyTown(struct town* L) {
    return L->next == NULL;
}

int IsLastDistrict(struct district* P, struct district* L)
{
    return P->Next==NULL;
}
int IsLastTown(struct town* P, struct town* L)
{
    return P->next==NULL;
}


void printMenu();
//loud
struct district* load(struct district* L);
struct district* addNewDistrictOrFind(char newName[], struct  district* head);
void addTownToDistrict(int newPopulation, char newName[], struct  district* currentDistrict);
void printDistrictsBeforeSorting(struct district* head);
void printTownOfDistrict(struct district* head);
//radix sort
struct district* radixSort(struct district* head);
int maxLength(struct district* head);
void addSymbol(struct district* head, int max);
struct district* cutDistrict(struct district* head, struct district* theDistrict);
void concatDistrictLast(struct district* toHead, struct district* theDistrict);
void initialization(struct district* Head,  struct district*  latter[]);
struct district* take(struct district* headOfChar[]);
void give(struct district* Head,struct district* latter[],int index);
void removeSymbol(struct district* head, int max);
void printTheSortedInformation(struct district* head);
void printTheSortedInformationForEveryDistrict(struct district* head);
//****************ENDOFRADIXSORT************************************
struct district* sortTown(struct district* L);
struct district* findDistrict(struct district* head,char name[]);
struct town* findTown(struct town* head,char name[]);
struct district* addDistrict(struct district* L);
struct district* addTown(struct district* L);
void DeleteAllDistrict(struct district* L);
void DeleteAllTowns(struct town* L);
void DeleteCompleteDistrict(struct district* L);
void DeleteTown(struct district* L);
void printThePopulationOfPalestine(struct district* head);
void printTheMaxTownPopulation(struct district* head);
struct town* maxTownPopulationInDistrict(struct district* head);
void printTheMinTownPopulation(struct district* head);
struct town* minTownPopulationInDistrict(struct district* head);
void printDistrict(struct district* head);
struct district* changePopulation(struct district* L);
void printOnFile(struct district* head);
int main(){

    struct district* l1;
    l1 = MakeEmptyDistrict(l1);
    struct district* l2;
    l2 = MakeEmptyDistrict(l2);
    int op;

    do {
        printMenu();
        printf("please enter an operation : ");
        scanf("%d", &op);
        getchar();
        printf("\n");

        switch (op) {
            case 1:
                l1 = load(l1);
                l2 = load(l2);
                break;

            case 2:
                printDistrictsBeforeSorting(l2);
                break;

            case 3:
                l1 = radixSort(l1);
                break;

            case 4:
                l1 = sortTown(l1);
                break;

            case 5:
                printTheSortedInformation(l1);
                break;

            case 6:
                l1 = addDistrict(l1);
                break;

            case 7:
                l1 = addTown(l1);
                break;

            case 8:
                DeleteTown(l1);
                break;

            case 9:
                DeleteCompleteDistrict(l1);
                break;

            case 10:
                printThePopulationOfPalestine(l1);
                break;
            case 11:
                printTheMaxTownPopulation(l1);
                break;
            case 12:
                printTheMinTownPopulation(l1);
                break;
            case 13:
                printDistrict(l1);
                break;
            case 14: l1 = changePopulation(l1);
                break;
            case 15:
                printOnFile(l1);
                break;
            case 16:
                printf("exit....");
                break;
            default:
                printf("not valid operation\n");
        }

    } while (op != 16);

    DeleteAllDistrict(l1);
    DeleteAllDistrict(l2);

    return 0;
}
void printMenu(){
    printf("1-Load the input file\n");
    printf("2-Print the loaded information before sorting\n");
    printf("3-Sort the districts alphabetically\n");
    printf("4-Sort the towns base on population\n");
    printf("5-Print the sorted information\n");
    printf("6-Add a new district\n");
    printf("7-Add a new town\n");
    printf("8-Delete a town\n");
    printf("9-Delete a complete district\n");
    printf("10-Calculate the population of Palestine\n");
    printf("11-the max town\n");
    printf("12-the min town\n");
    printf("13-Print the districts and their total population\n");
    printf("14-Change the population of a town\n");
    printf("15-Save to output file\n");
    printf("16-Exit\n");
    printf("\n");
}
struct district* load(struct district* L){
    //open the file
    FILE *in;
    in= fopen("districts.txt","r");
    //
    char currentDistrict[50], currentTown[50];
    int currentPopulation;
    // to connect between the two main function
    // knowing which district we will load the town in it
    struct district *ptr_current_district;
    // read a complete line
    char line[50];
    // the main loop for reading the whole file and load it
    // in each line we read the information and loud it in the right place
    // split the line and send the needed information for the two main function
    while (fgets(line,50,in) != NULL) {


        // split the name of district
        char *ptr = strtok(line, "|");
        strcpy(currentDistrict, ptr);
        // add a new district if not exist or point to the district we will add town to it
        ptr_current_district = addNewDistrictOrFind(currentDistrict, L);

        // split the name of town
        ptr = strtok(NULL, "|");
        strcpy(currentTown, ptr);
        // split the number of town
        ptr = strtok(NULL, "|");
        currentPopulation=atoi(ptr);
        // add tow n to right district using the (ptr_current_district)
        addTownToDistrict(currentPopulation, currentTown, ptr_current_district);
    }
    printf("\nloading success\n");
    fclose(in);
    return L;
}

struct district *addNewDistrictOrFind(char newName[], struct  district* head){

    struct  district* currentDistrict=head;
    // find the district OR point to the last district to add after it
    while(currentDistrict->Next != NULL && strcmp(currentDistrict->Next->name ,newName) != 0)
        currentDistrict = currentDistrict->Next;

    /* if we reach the last district then there no district with the same name
     *here we need to make new district and add new information to it*/
    if(currentDistrict->Next==NULL ){
        //initializing and declaring for the new district
        struct district *newDistrict;
        newDistrict = (struct district *) malloc(sizeof(struct district));
        strcpy(newDistrict->name, newName);
        // adding to the linked list
        newDistrict->Next = currentDistrict->Next;
        currentDistrict->Next = newDistrict;
        newDistrict->pre = currentDistrict;
        // initializing a new linked list for towns
        newDistrict->townsOFDistrict= MakeEmptyTown(NULL);
        newDistrict->totalPopulation=0;

        return newDistrict;
    } else // if there is already a district with the same name we will just return the reference
        return currentDistrict->Next;
}


void addTownToDistrict(int newPopulation, char newName[], struct  district* currentDistrict){

    struct town* lastTown = currentDistrict->townsOFDistrict;
    while(lastTown->next != NULL && strcmp(lastTown->next->name,newName) != 0)
        lastTown = lastTown->next;


    if(lastTown->next == NULL) {
        //initializing and declaring for the new town
        struct town *temp;
        temp = (struct town *) malloc(sizeof(struct town));
        strcpy(temp->name, newName);
        temp->population = newPopulation;
        // adding to linked list of towns
        temp->next = lastTown->next;
        lastTown->next = temp;
        temp->pre = lastTown;
        // adding the new population to the total population of the district
        currentDistrict->totalPopulation += newPopulation;
    } else{ // if it is already a town with the same name we overwrite the new information on it
        lastTown->next->population=newPopulation;
    }


}

void printDistrictsBeforeSorting(struct district* head){

    struct district* P = head;
    if(IsEmptyDistrict(head))
        printf("Empty list\n");
    else
        do{
            P=P->Next;
            printTownOfDistrict(P);
        }while( !IsLastDistrict(P, head) );
    printf("\n");
}
void printTownOfDistrict(struct district* head){

    struct town* P = head->townsOFDistrict;
    if(IsEmptyTown(head->townsOFDistrict))
        printf("%s|there is no towns\n",head->name);
    else
        do{
            P=P->next;
            printf("%s|%s|%d\n",head->name ,P->name, P->population);
        }while( !IsLastTown(P, head->townsOFDistrict) );
}
//****************************radixSort***********************************************

struct district* radixSort(struct district* head){

    int longestLength = maxLength(head);
    int currentIndix = longestLength-1;
    struct district* latter[53];

    initialization(head,latter);

    struct district* series = take(latter);
    for (int i = 0; i < longestLength; ++i) {
        give(series,latter,currentIndix);
        series=take(latter);
        currentIndix--;
    }

    removeSymbol(series,longestLength);

    return series;

}

int maxLength(struct district* head)
{
    struct district* maxDistrict=head->Next;
    int max = strlen(maxDistrict->name);
    while (maxDistrict != NULL) {
        if(max < strlen(maxDistrict->name))
            max = strlen(maxDistrict->name);

        maxDistrict = maxDistrict->Next;
    }
    return max;
}

void addSymbol(struct district* head, int max)
{
    struct district* tempDistrict=head->Next;
    while (tempDistrict != NULL){
        int length= strlen(tempDistrict->name);

        if(length<max){
            char *ptr = &(tempDistrict->name[length-1]);
            ptr++;
            for (int i = 0; i < (max-length); ++i,++ptr) {
                *ptr ='^';
            }
            *ptr=NULL;
        }

        tempDistrict=tempDistrict->Next;
    }

}

struct district* cutDistrict(struct district* head, struct district* theDistrict)
{
    head->Next=theDistrict->Next;
    if(theDistrict->Next !=NULL)
        theDistrict->Next->pre=head;
    return theDistrict;
}
void concatDistrictLast(struct district* toHead, struct district* theDistrict){
    struct district* tempDistrict = toHead;
    while(tempDistrict->Next != NULL)
        tempDistrict = tempDistrict->Next;

    theDistrict->Next=NULL;
    tempDistrict->Next=theDistrict;
    theDistrict->pre=tempDistrict;

}

void initialization(struct district* Head,  struct district*  latter[]){
    int longestLength = maxLength(Head);
    addSymbol(Head,longestLength);

    for (int i = 0; i < 53; ++i) {
        latter[i] = MakeEmptyDistrict(latter[i]);
    }

    latter[0]->name[0]='^';
    latter[0]->name[1]=NULL;
    for (int i = 1,j='A'; i < 27; ++i,++j) {
        latter[i]->name[0]=j;
        latter[i]->name[1]=NULL;
    }
    for (int i = 27,j='a'; i < 53; ++i,++j){
        latter[i]->name[0]=j;
        latter[i]->name[1]=NULL;
    }




    struct district*  tempDistrict = Head->Next;
    int maxlength= maxLength(Head);

    while (tempDistrict != NULL){

        char *ptr= &(tempDistrict->name[maxlength-1]);
        for (int i = 0; i < 53; ++i) {
            if (*ptr == latter[i]->name[0])
            {
                struct district* theCutDistrict = cutDistrict(Head, tempDistrict);
                concatDistrictLast(latter[i], theCutDistrict);
                tempDistrict=Head->Next;
                break;
            }

        }

    }

}

struct district* take(struct district* headOfChar[]){

    struct district* Head;
    Head = MakeEmptyDistrict(Head);
    for (int i= 0; i < 53; ++i) {
        struct district* tempDistrict = headOfChar[i]->Next;
        while (tempDistrict != NULL)
        {
            struct district* theCutDistrict=cutDistrict(headOfChar[i],tempDistrict);
            concatDistrictLast(Head, theCutDistrict);
            tempDistrict=headOfChar[i]->Next;
        }
    }

    return Head;

}
void give(struct district* Head,struct district* latter[],int index)
{
    struct district*  tempDistrict = Head->Next;
    while (tempDistrict != NULL)
    {

        char *ptr= &(tempDistrict->name[index]);
        for (int i = 0; i < 53; ++i) {
            if (*ptr == latter[i]->name[0])
            {
                struct district* theCutDistrict = cutDistrict(Head, tempDistrict);
                concatDistrictLast(latter[i], theCutDistrict);
                tempDistrict=Head->Next;
                break;
            }

        }

    }

}
void removeSymbol(struct district* head, int max){

    struct district* tempDistrict=head->Next;
    while (tempDistrict != NULL){
        strtok(tempDistrict->name,"^");
        tempDistrict=tempDistrict->Next;
    }

}
//******************************endOfradixsort**********************************
void printTheSortedInformation(struct district* head){

    struct district* P = head;
    if(IsEmptyDistrict(head))
        printf("Empty list \n");
    else
        do{
            P=P->Next;
            printf("%s District, population=%d\n",P->name,P->totalPopulation);
            printTheSortedInformationForEveryDistrict(P);
        }while( !IsLastDistrict(P, head) );
    printf("\n");


}
void printTheSortedInformationForEveryDistrict(struct district* head){
    struct town* P = head->townsOFDistrict;
    if(IsEmptyTown(head->townsOFDistrict))
        printf(" no towns\n", head->name);
    else
        do{
            P=P->next;
            printf("%s,%d\n", P->name, P->population);
        }while( !IsLastTown(P, head->townsOFDistrict) );



}
struct district* sortTown(struct district* L){
    struct district* theDistrict=L->Next;
    while (theDistrict != NULL)
    {
        struct town* theTown = theDistrict->townsOFDistrict->next;
        while (theTown != NULL){
            struct town* compTown=theTown->next;
            while (compTown != NULL){

                if(compTown->population < theTown->population)
                {
                    struct town* temp;
                    temp= MakeEmptyTown(temp);

                    strcpy(temp->name,compTown->name);
                    strcpy(compTown->name,theTown->name);
                    strcpy(theTown->name,temp->name);
                    temp->population=compTown->population;
                    compTown->population= theTown->population;
                    theTown->population=temp->population;

                }

                compTown=compTown->next;
            }

            theTown=theTown->next;
        }


        theDistrict=theDistrict->Next;
    }

    return L;

}

struct district* findDistrict(struct district* head,char name[]){
    struct district* myDistrict=head->Next;
    while (myDistrict != NULL && strcmp(myDistrict->name, name) != 0 )
        myDistrict=myDistrict->Next;
    // may be NULL or point to real district
    return myDistrict;

}

struct town* findTown(struct town* head,char name[]){
    struct town* theTown=head->next;
    while (theTown != NULL && strcmp(theTown->name, name) != 0 )
        theTown=theTown->next;
    // may be NULL or point to real town
    return theTown;

}
struct district* addDistrict(struct district* L){
    // read the name
    char nameOfDistrict[50];
    printf("please enter the name of the district\n");
    gets(nameOfDistrict);
    // check if there is district already
    struct district* checkIfThereIs = findDistrict(L,nameOfDistrict);
    if(checkIfThereIs != NULL)
    {
        printf("there is already district with the same name\n");
        return L;
    }
    //make new district in memory
    struct district* newDistrict;
    newDistrict= MakeEmptyDistrict(NULL);
    // adding the information to it from user
    strcpy(newDistrict->name,nameOfDistrict);
    //connect it to the first node in the district
    newDistrict->Next=L->Next;
    L->Next=newDistrict;
    newDistrict->pre=L;
    //if we want add district to empty linked list
    if(newDistrict->Next != NULL)
        newDistrict->Next->pre=newDistrict;
    // sorting the district
    L=radixSort(L);
    return L;
}
struct district* addTown(struct district* L)
{
    // read the name
    char nameOfDistrict[50];
    printf("please enter the name of the district\n");
    gets(nameOfDistrict);
    // check if there is district with same name
    struct district* theDistrict=findDistrict(L,nameOfDistrict);
    if(theDistrict == NULL)
    {
        printf("there is no district with the same name\n");
        return L;
    } else { // if the re is a district with the same name we start the process of adding town to it
        //read the name
        char nameOfTown[50];
        printf("please enter the name of the new town\n");
        gets(nameOfTown) ;
        // check if there is already town with same name
        struct town* checkIfThereIs=findTown(theDistrict->townsOFDistrict,nameOfTown);
        if(checkIfThereIs != NULL){
            printf("there is already town with the same name\n");
            return L;
        }
        // if not we start the process of adding it to a specific district
        //read the population
        int population;
        printf("please enter the population\n");
        scanf("%d", &population);
        //make new town in memory
        struct town* newTown;
        newTown= MakeEmptyTown(NULL);
        // adding the information to it from user
        strcpy(newTown->name, nameOfTown);
        newTown->population=population;
        theDistrict->totalPopulation +=population;
        // connect it to the first node in the town
        newTown->next = theDistrict->townsOFDistrict->next;
        theDistrict->townsOFDistrict->next = newTown;
        newTown->pre = theDistrict->townsOFDistrict;
        // if town in the district was empty we need to check
        if(newTown->next != NULL)
            newTown->next->pre = newTown;

        return L;

    }


}

void DeleteAllDistrict(struct district* L){
    struct district* P, *temp;
    P = L->Next;
    L->Next = NULL;
    while(P != NULL){
        DeleteAllTowns(P->townsOFDistrict);
        temp = P->Next;
        free(P);
        P=temp;
    }
    free(L->townsOFDistrict);
    free(L);
}
void DeleteAllTowns(struct town* L){
    struct town* P, *temp;
    P = L->next;
    L->next = NULL;
    while(P != NULL){

        temp = P->next;
        free(P);
        P=temp;
    }
    free(L);
}

void DeleteCompleteDistrict(struct district* L){
    char nameOfDistrict[50];
    printf("please enter the name of the district\n");
    gets(nameOfDistrict);
    // find the district we want to delete
    struct district* theDeletedDistrict = findDistrict(L, nameOfDistrict);
    if(theDeletedDistrict == NULL)
        printf("there is no district with the same name\n");
    else
    {
        //delete the towns in the district and the head
        DeleteAllTowns(theDeletedDistrict->townsOFDistrict);

        // change the pre and next of node before deleting
        if( !IsLastDistrict(theDeletedDistrict,L) )
            theDeletedDistrict->Next->pre= theDeletedDistrict->pre;
        theDeletedDistrict->pre->Next=theDeletedDistrict->Next;
        // delete the district
        free(theDeletedDistrict);
    }
}
void DeleteTown(struct district* L){
    // read the name of district
    char nameOfDistrict[50];
    printf("please enter the name of the district\n");
    gets(nameOfDistrict);
    // find the district
    struct district* theDeletedDistrict = findDistrict(L, nameOfDistrict);
    //check if the district not exist
    if(theDeletedDistrict == NULL)
        printf("there is no district with the same name\n");
    else if(IsEmptyTown(theDeletedDistrict->townsOFDistrict))
        printf("there is no towns to delete\n");
        // if it exists we start the process of deleting town
    else {
        // raed the name of town
        char nameOfTown[50];
        printf("\nplease enter the name of the town\n");
        gets(nameOfTown);
        // find the town
        struct town *theDeletedTown = findTown(theDeletedDistrict->townsOFDistrict, nameOfTown);
        // check if town not exist
        if (theDeletedTown == NULL){
            printf("there is no Town with the same name\n");
        }
            // if it exists we delete the town
        else {
            // decreasing the total population
            theDeletedDistrict->totalPopulation -= theDeletedTown->population;
            // change the pre and next of node before deleting
            if (!IsLastTown(theDeletedTown, L->townsOFDistrict))
                theDeletedTown->next->pre = theDeletedTown->pre;
            theDeletedTown->pre->next = theDeletedTown->next;
            // delete the Town
            free(theDeletedTown);

        }


    }

}

void printThePopulationOfPalestine(struct district* head){
    struct district* P = head;
    long totalPopulation=0;
    if(IsEmptyDistrict(head))
        printf("there is no population\n");
    else
        do{
            P=P->Next;
            totalPopulation+= P->totalPopulation;
        }while( !IsLastDistrict(P, head) );

    printf("the total population of palestine is : %ld\n", totalPopulation);

}

void printTheMaxTownPopulation(struct district* head) {
    struct district *P = head;
    struct district *whichDistrict = head->Next;
    if (IsEmptyDistrict(head))
        printf("there is no population\n");
    else {
        struct town *maxTownInAllDistrict = maxTownPopulationInDistrict(P);
        while (maxTownInAllDistrict == NULL){
            P=P->Next;
            maxTownInAllDistrict= maxTownPopulationInDistrict(P);
            whichDistrict=P;
        }

        do {
            P = P->Next;
            struct town *maxTownInNextDistrict = maxTownPopulationInDistrict(P);
            while (maxTownInNextDistrict == NULL){
                P=P->Next;
                maxTownInNextDistrict = maxTownPopulationInDistrict(P);
            }
            if (maxTownInNextDistrict->population > maxTownInAllDistrict->population) {
                maxTownInAllDistrict = maxTownInNextDistrict;
                whichDistrict = P;
            }

        } while (!IsLastDistrict(P, head));

        printf("the max town population in all district is : %s | %s | %d\n", whichDistrict->name,
               maxTownInAllDistrict->name, maxTownInAllDistrict->population);

    }
}

struct town* maxTownPopulationInDistrict(struct district* head){
    struct town* P = head->townsOFDistrict;
    struct town* maxTown=P->next;
    if(IsEmptyTown(head->townsOFDistrict))
        return NULL;
    else
        do{
            P=P->next;
            if(maxTown->population < P->population)
                maxTown = P;

        }while( !IsLastTown(P, head->townsOFDistrict) );

    return maxTown;

}
void printTheMinTownPopulation(struct district* head)
{
    struct district* P = head;

    struct district* whichDistrict=head->Next;
    if(IsEmptyDistrict(head))
        printf("there is no population\n");
    else {
        struct town* minTownInAllDistrict = minTownPopulationInDistrict(P);
        while (minTownInAllDistrict==NULL)
        {
            P=P->Next;
            minTownInAllDistrict= minTownPopulationInDistrict(P);
            whichDistrict=P;
        }

        do {
            P = P->Next;
            struct town *minTownInNextDistrict = minTownPopulationInDistrict(P);
            while (minTownInNextDistrict == NULL){
                P=P->Next;
                minTownInNextDistrict = minTownPopulationInDistrict(P);
            }
            if (minTownInNextDistrict->population < minTownInAllDistrict->population) {
                minTownInAllDistrict = minTownInNextDistrict;
                whichDistrict = P;
            }

        } while (!IsLastDistrict(P, head));

        printf("the min town population in all district is : %s | %s | %d\n", whichDistrict->name,
               minTownInAllDistrict->name, minTownInAllDistrict->population);

    }
}
struct town* minTownPopulationInDistrict(struct district* head)
{
    struct town* P = head->townsOFDistrict;
    struct town* minTown=P->next;
    if(IsEmptyTown(head->townsOFDistrict))
        return NULL;
    else
        do{
            P=P->next;
            if(minTown->population > P->population)
                minTown = P;

        }while( !IsLastTown(P, head->townsOFDistrict) );
    return minTown;
}
void printDistrict(struct district* head){

    struct district* P = head;
    if(IsEmptyDistrict(head))
        printf("Empty list \n");
    else
        do{
            P=P->Next;
            printf("%s District, population=%d\n",P->name,P->totalPopulation);
        }while( !IsLastDistrict(P, head) );
    printf("\n");

}

struct district* changePopulation(struct district* L){
    // read the name
    char nameOfDistrict[50];
    printf("please enter the name of the district\n");
    gets(nameOfDistrict);
    // check if there is district with same name
    struct district* theDistrict=findDistrict(L,nameOfDistrict);
    if(theDistrict == NULL)
    {
        printf("there is no district with the same name\n");
        return L;
    } else { // if the re is a district with the same name we start the process of finding the town
        //read the name
        char nameOfTown[50];
        printf("please enter the name of the town\n");
        gets(nameOfTown) ;
        // finding the town
        struct town* checkIfThereIs=findTown(theDistrict->townsOFDistrict,nameOfTown);
        if(checkIfThereIs == NULL){
            printf("there is no town with the same name\n");
            return L;
        }
        // if not we start the process of changing population
        //read the newPopulation
        int newPopulation;
        printf("please enter the newPopulation\n");
        scanf("%d", &newPopulation);
        // change it
        theDistrict->totalPopulation -= checkIfThereIs->population;
        checkIfThereIs->population=newPopulation;
        theDistrict->totalPopulation+=newPopulation;

        return L;
    }



}
void printOnFile(struct district* head){
    FILE *output;

    output=fopen("sorted_districts.txt","w");


    struct district* P = head;
    if(IsEmptyDistrict(head))
        fprintf(output,"Empty list \n");
    else
        do{
            P=P->Next;
            fprintf(output,"%s District, population=%d\n",P->name,P->totalPopulation);

            struct town* T = P->townsOFDistrict;
            if(IsEmptyTown(P->townsOFDistrict))
                fprintf(output,"there is no towns\n", P->name);
            else
                do{
                    T=T->next;
                    fprintf(output,"%s,%d\n", T->name, T->population);
                }while( !IsLastTown(T, P->townsOFDistrict) );


        }while( !IsLastDistrict(P, head) );



    fclose(output);
}
