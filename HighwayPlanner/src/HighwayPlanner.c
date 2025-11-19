
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define addStation 		"aggiungi-stazione"
#define deleteStation 	"demolisci-stazione"
#define addCar 			"aggiungi-auto"
#define deleteCar 		"rottama-auto"
#define planTrack 		"pianifica-percorso"

#define ADD_STATION_CMD_SIZE	17
#define DEL_STATION_CMD_SIZE	18
#define ADD_CAR_CMD_SIZE		13
#define DEL_CAR_CMD_SIZE		12
#define PLAN_TRACK_CMD_SIZE		18

#define MAX_INSTRUCTION_LENGHT 19
#define MAX_NUMBER_PARAMETERS 514

#define MAX_NUM_STATIONS	30000
#define MAX_NUM_CARS		(30000*150)	


typedef struct Cars {
    int autonomy;
    int height;
    struct Cars* topCar;
    struct Cars* leftCar;
    struct Cars* rightCar;
    int numberOfCarsSameAutonomy;
} Cars;



//Representation of a station identified by its position, the cars in the station and the height and the  reference to its left and right stations (in the tree representation)
typedef struct Station {
    int distance;
    int height;
    struct Station* topStation;
    struct Station* leftStation;
    struct Station* rightStation;
    int numberOfCars;
    Cars* maxAutonomyCar;
    Cars* carsRoot;
} Station;

//Representation of a highway identified by its first station, its last station, its middle station (root of the tree) and the number of stations currently active
typedef struct Highway {
	struct Station* firstStation;
    struct Station* middleStation;
    struct Station* lastStation;
    int numberOfStations;
} Highway;

/*
 * Variabili Globali
 */

//Pool of stations that can be allocated
Station astPoolOfStations[MAX_NUM_STATIONS];
Station *apPointersToPoolStation[MAX_NUM_STATIONS];
unsigned int uiCurrentFreeBufferStation = 0;

//Pool of cars that can be allocated
Cars astPoolOfCars[MAX_NUM_CARS];
Cars *apPointersToPoolCars[MAX_NUM_CARS];
unsigned int uiCurrentFreeBufferCars = 0;


Station* newNode(int distance, int carNumber, int carAutonomy[]);

//Function that inserts a station to the highway (if there is not one at that distance yet) with all its cars
void addingStation(Highway *highway, int stationDistance, int carNumber, int carAutonomy[]);
Station* insert(Station* station, int distance, int carNumber, int carAutonomy[]);


//Function that removes a station from the highway (if there is one at that distance) with all its cars
void deletingStation(Highway *highway, int stationDistance);

//Function that inserts a car to the station (if there is one at that distance)
void addingCar(Highway *highway, int stationDistance, int carAutonomy);

//Function that removes  a car from the station (if there is one at that distance and if that is a car with the indicated autonomy)
void deletingCar(Highway *highway, int stationDistance, int carAutonomy);

//Function that finds the track with the lower number of stops
void planningTrack(Highway *highway, int startingDistance, int arrivingDistance);

//Function that finds the track in case of trip from a lower distance to an higher distance
bool crescentTrack(Station *startingStation, Station *arrivingStation, int directTrack[], int *numberOfStep);

//Function that finds a track in case of trip from an higher distance to a lower distance
bool decrescentTrack(Station *startingStation, Station *arrivingStation, int *numberOfStep);

//Function that optimize the track (according to the specifics) in case of trip from an higher distance to a lower distance
void optimizeDecrescentTrack(Station *optimalTrack[], int numberOfStep);

//Function that verifies if is possible to travel from a station to another one
bool canTravel(Station *startingStation, Station *arrivingStation);

//Function that updates the high of a node of the tree
void updateHeight(Station *node);

//Function that calculates the balance factor of a node of the tree
int getBalance(Station *N);

//Function that rotate a (sub)tree toward left
//Station *rotateLeft(Highway *highway, Station *root);
Station *leftRotate(Station *x);

//Function that rotate a (sub)tree toward right
Station *rightRotate(Station *y);

//Function that retrieves the node with the max lower value of a node of the tree
Station *precStation(Station *node);

//Function that retrieves the node with the min higher value of a node of the tree
Station *nextStation(Station *node);

//Function that retreives the node of the (sub)tree with the minimum distance value
Station *minStation(Station *node);

//Function that retreives the node of the (sub)tree with the maximum distance value
Station *maxStation(Station *node);

//Function that retreives the node of the (sub)tree with the indicated distance value
Station *findStation(Station *node, int distance);

Station *allocStation(void);
void vFreeStation (Station *freedStation);
Cars *allocCars(void);
void vFreeCars (Cars *freedCars);
Cars* newCars(int carAutonomy);
void addCarToStation (Station * station, int carAutonomy);
void deletingCarFromTree(Station *station, Cars *carToDelete);
Station* bilanciamento (Station* station);

//Function that elaborate the input
void handleInputUnlocked(Highway* highway);


//Main function of the program
int main() {

    //The highway where are located the stations
    Highway highway;

    unsigned int uiIndex;

    //Initialization of the highway
    highway.firstStation = NULL;
    highway.middleStation = NULL;
    highway.lastStation = NULL;
    highway.numberOfStations = 0;



    Station* pCurrentBufferStation = astPoolOfStations;
    for (uiIndex = 0; uiIndex < MAX_NUM_STATIONS; uiIndex++){
    	apPointersToPoolStation[uiIndex] = pCurrentBufferStation;
    	pCurrentBufferStation++;
    }

    Cars* pCurrentBufferCar = astPoolOfCars;
    for (uiIndex = 0; uiIndex < MAX_NUM_CARS; uiIndex++){
    	apPointersToPoolCars[uiIndex] = pCurrentBufferCar;
    	pCurrentBufferCar++;
    }

    handleInputUnlocked (&highway);

    return 0;
}

void handleInputUnlocked(Highway* highway)
{
  register int c = getchar_unlocked();
  char instruction[MAX_INSTRUCTION_LENGHT];
  int parameters[MAX_NUMBER_PARAMETERS];
  unsigned int uiCounterCommandChar = 0;
  unsigned int uiCounterSpazi = 0;
  unsigned int uiIndexParam = 0;
  bool bExit = false;

  while (c != EOF){

	  uiCounterSpazi = 0;
	  uiCounterCommandChar = 0;
	  uiIndexParam = 0;
	  bExit = false;
	  while ((!bExit) && (c != EOF)){
		  switch (c){
		  case '0':
		  case '1':
		  case '2':
		  case '3':
		  case '4':
		  case '5':
		  case '6':
		  case '7':
		  case '8':
		  case '9':
			  parameters[uiIndexParam] = parameters[uiIndexParam]*10 + (c-48);
			  break;
		  case '\n':
			  bExit = true;

			  switch (uiCounterCommandChar){
			  case ADD_STATION_CMD_SIZE:
			      addingStation(highway, parameters[0], parameters[1], &parameters[2]);
				  break;
			  case DEL_STATION_CMD_SIZE:
				  if (instruction[0] == 'd'){
				        deletingStation(highway, parameters[0]);
				        if (highway->middleStation != NULL){
				        	highway->middleStation = bilanciamento (highway->middleStation);
				        }
				  }else{
				      planningTrack(highway, parameters[0], parameters[1]);

				  }
				  break;
			  case ADD_CAR_CMD_SIZE:
			        addingCar(highway, parameters[0], parameters[1]);
				  break;
			  case DEL_CAR_CMD_SIZE:
			        deletingCar(highway, parameters[0], parameters[1]);
				  break;
			  default:
				  printf ("ERROR COMMAND count %d, %s", uiCounterCommandChar, instruction);
				  exit(0);
			  }

			  break;
		  case ' ':
			  if (uiCounterSpazi > 0){
				  uiIndexParam++;
			  }
			  parameters[uiIndexParam] = 0;
			  uiCounterSpazi++;
			  break;
		  default:
			  instruction[uiCounterCommandChar]=c;
			  uiCounterCommandChar++;
		  }

		  c = getchar_unlocked();
	  }
  }
}


//Function that removes a station from the highway (if there is one at that distance) with all its cars
void deletingStation(Highway *highway, int stationDistance) {

    //Pointer to the current station of the highway
    Station *currentStation = highway -> middleStation;
    //Pointer to the parent of the current station of the highway
    Station *parentStation = NULL;

    //Finding the station to delete
    while ((currentStation != NULL) && (currentStation->distance != stationDistance)){
    	parentStation = currentStation;
        if (stationDistance < currentStation -> distance) {
            currentStation = currentStation -> leftStation;
        } else {
            currentStation = currentStation -> rightStation;
        }
    }

    if (currentStation == NULL){

        printf("non demolita\n");
    	return;
    }


    if ((currentStation->leftStation == NULL) && (currentStation->rightStation == NULL)&&(currentStation->topStation == NULL)){

    	vFreeStation (currentStation);
		highway -> middleStation = NULL;
    }else{
		if ((currentStation->leftStation == NULL) || (currentStation->rightStation == NULL)){
			Station* newStation;
			if (currentStation->leftStation == NULL){
				newStation = currentStation->rightStation;
			} else {
				newStation = currentStation->leftStation;
			}

			if (parentStation == NULL){
				vFreeStation (currentStation);
				highway -> middleStation = newStation;
				newStation->topStation = NULL;
			}else{

				if (currentStation == parentStation->leftStation){
					parentStation->leftStation = newStation;
				}else{
					parentStation->rightStation = newStation;
				}
				if (newStation != NULL){
					newStation->topStation = parentStation;
				}
				vFreeStation (currentStation);
			}
		}else{

			Station* temp;
			temp = currentStation->rightStation;

			if (currentStation->topStation == NULL){

				temp->topStation = NULL;
				highway->middleStation = temp;

			}else{

				if (currentStation->topStation->rightStation == currentStation)
				{
					currentStation->topStation->rightStation = temp;
					temp->topStation = currentStation->topStation;
				}else{
					currentStation->topStation->leftStation = temp;
					temp->topStation = currentStation->topStation;
				}
			}

			while (temp->leftStation != NULL){
				temp = temp->leftStation;
			}
			temp->leftStation = currentStation->leftStation;
			temp->leftStation->topStation = temp;

			vFreeStation (currentStation);

		}

	}


	highway -> numberOfStations --;
	printf("demolita\n");

    return;
}

//Function that inserts a car to the station (if there is one at that distance)
void addingCar(Highway *highway, int stationDistance, int carAutonomy) {

    //Pointer to the current station of the highway
    Station *currentStation = NULL;

    //Finding the station to add the car on
    currentStation = findStation(highway -> middleStation, stationDistance);

    //Case of station found
    if((currentStation != NULL) && (currentStation -> distance == stationDistance)){
    	addCarToStation (currentStation, carAutonomy);
        currentStation -> numberOfCars ++;

        printf("aggiunta\n");
    } else {
        //Case of station not found
        printf("non aggiunta\n");
    }

    return;
}

//Function that removes  a car from the station (if there is one at that distance and if that is a car with the indicated autonomy)
void deletingCar(Highway *highway, int stationDistance, int carAutonomy) {

    //Pointer to the current station of the highway
    Station *currentStation = NULL;
    Cars* carToDelete = NULL;

	//Finding the station to delete the car from
    currentStation = findStation(highway -> middleStation, stationDistance);

    //Case of station found
    if((currentStation != NULL) && (currentStation -> distance == stationDistance)){

    	carToDelete = (Cars*)findStation ((Station *)currentStation->carsRoot, carAutonomy);
    	if (carToDelete != NULL){
    		if (carToDelete->numberOfCarsSameAutonomy > 1){
    			carToDelete->numberOfCarsSameAutonomy--;
    		}else{
    			deletingCarFromTree (currentStation, carToDelete);
    			currentStation->carsRoot = (Cars*)bilanciamento ((Station*)currentStation->carsRoot);
    		}
            currentStation -> numberOfCars --;
            printf("rottamata\n");

    	}else{
            //Case of station not found
            printf("non rottamata\n");
    	}
    } else {
        //Case of station not found
        printf("non rottamata\n");
    }

    return;

}

//Function that finds the track with the lower number of stops
void planningTrack(Highway *highway, int startingDistance, int arrivingDistance) {
    //The starting station to start the track from
    Station *startingStation = NULL;
    //The arriving station to finish the track in
    Station *arrivingStation = NULL;
    //The list of the distances of the stations of the track
    int directTrack[highway -> numberOfStations];
    //The list of the distances of the stations of the track
    int numberOfStep = 0;
    int i = 0;

    //Finding the starting station and the arriving station
	startingStation = findStation(highway -> middleStation, startingDistance);
    arrivingStation = findStation(highway -> middleStation, arrivingDistance);


    if((startingStation != NULL) && (arrivingStation != NULL)) {
    	//Case of stations found
	    if(startingDistance < arrivingDistance) {
	        //Case of crescent track
	        if(crescentTrack(startingStation, arrivingStation, directTrack, &numberOfStep)) {
            	for(i = numberOfStep - 1; i >= 0; i --) {
            		printf("%d", directTrack[i]);
					if (i > 0){
					   printf(" ");
					}
            	}
	            printf ("\n");
	        } else {
	            //Case of track not found
	            printf("nessun percorso\n");
	        }
	    } else if(startingDistance > arrivingDistance) {
            //Case of decrescent track
            if(decrescentTrack(startingStation, arrivingStation, &numberOfStep)) {

            	Station *reverseTrack[numberOfStep];

            	reverseTrack[0] = startingStation;
            	reverseTrack[numberOfStep - 1] = arrivingStation;
            	optimizeDecrescentTrack(reverseTrack, numberOfStep);
            	for(i = 0; i < numberOfStep; i ++) {
            		printf("%d", reverseTrack[i] -> distance);
					if (i < numberOfStep - 1){
					   printf(" ");
					}
            	}
            	printf("\n");
            } else {
                //Case of track not found
	            printf("nessun percorso\n");
            }
	    } else if(startingDistance == arrivingDistance) {
	        //Case of coincidence of the stations
	        if(startingStation != NULL) {
	            printf("%d \n", startingDistance);
	        } else {
	            //Case of station not found
	            printf("nessun percorso\n");
	        }
	    }
    } else {
        //Case of station not found
       printf ("nessun percorso\n");
    }

    return;
}

//Function that finds the track in case of trip from a lower distance to an higher distance
bool crescentTrack(Station *startingStation, Station *arrivingStation, int directTrack[], int *numberOfStep) {

    Station *currentStation = startingStation;
    Station *intermediateStation = NULL;

    directTrack[*numberOfStep] = arrivingStation -> distance;
    (*numberOfStep) ++;
	while(currentStation != arrivingStation) {
		if(canTravel(currentStation, arrivingStation)) {
			intermediateStation = currentStation;
			directTrack[*numberOfStep] = intermediateStation -> distance;
			(*numberOfStep) ++;
			currentStation = startingStation;
			arrivingStation = intermediateStation;
		}else{
			currentStation = nextStation(currentStation);
		}
	}
	if(currentStation == startingStation){
		return true;
	}else if (currentStation == arrivingStation){
		return false;
	}else{
		printf ("ERRORE current station %d\n", currentStation->distance);
		return false;
	}
}

//Function that finds a track in case of trip from an higher distance to a lower distance
bool decrescentTrack(Station *startingStation, Station *arrivingStation, int *numberOfStep) {


    Station *currentStation = startingStation;
    Station *intermediateStation = NULL;

    (*numberOfStep) ++;
	while(currentStation != arrivingStation) {
		if(canTravel(currentStation, arrivingStation)) {
			intermediateStation = currentStation;
			//Insertion of the step in the head of the track
			(*numberOfStep) ++;
			currentStation = startingStation;
			arrivingStation = intermediateStation;
		}else{
			currentStation = precStation(currentStation);
		}
	}
	if(currentStation == startingStation){
		return true;
	}else if (currentStation == arrivingStation){
		return false;
	}else{
		return false;
	}

}

//Function that optimize the track (according to the specifics) in case of trip from an higher distance to a lower distance
void optimizeDecrescentTrack(Station *reverseTrack[], int numberOfStep) {

	Station *currentStation = precStation(reverseTrack[0]);
	int reach = reverseTrack[0] -> distance - reverseTrack[0] -> maxAutonomyCar -> autonomy;
	int nextReach = reverseTrack[0] -> distance;
	int counter = 1;


	while(counter <  numberOfStep - 1) {
		if(currentStation -> distance >= reach) {
			reverseTrack[counter] = currentStation;
			if(currentStation -> maxAutonomyCar != NULL) {
				if(currentStation -> distance - currentStation -> maxAutonomyCar -> autonomy < nextReach) {
					nextReach = currentStation -> distance - currentStation -> maxAutonomyCar -> autonomy;
				}
			}
			currentStation = precStation(currentStation);
		} else {
			reach = nextReach;
			nextReach = reverseTrack[0] -> distance;
			counter ++;
		}
	}

	counter = numberOfStep - 2;
	currentStation = reverseTrack[counter];
	while(counter > 0) {

		if(canTravel(currentStation, reverseTrack[counter + 1])) {
			reverseTrack[counter] = currentStation;
			counter --;
			currentStation = reverseTrack[counter];
		} else {
			currentStation = nextStation(currentStation);
		}
	}

	return;
}

//Function that verifies if is possible to travel from a station to another one
bool canTravel(Station *startingStation, Station *arrivingStation) {

    int travelDistance = 0;

    if(arrivingStation -> distance > startingStation -> distance) {
        travelDistance = arrivingStation -> distance - startingStation -> distance;
    } else {
        travelDistance = startingStation -> distance - arrivingStation -> distance;
    }

    if (startingStation ->maxAutonomyCar != NULL){
        if (startingStation ->maxAutonomyCar->autonomy >= travelDistance || travelDistance == 0) {
            return true;
        }
    }

    return false;
}

//Function that updates the high of a node of the tree
void updateHeight(Station *node) {

    int leftHeight = 0;
    int rightHeight = 0;

    if(node -> leftStation != NULL) {
        leftHeight = node -> leftStation -> height;
    }

    if(node -> rightStation != NULL) {
        rightHeight = node -> rightStation -> height;
    }

    if(leftHeight > rightHeight) {
        node -> height = leftHeight + 1;
    } else {
        node -> height = rightHeight + 1;
    }
}

//Function that retrieves the node with the max lower value of a node of the tree
Station *precStation(Station *node) {

	Station *currentStation = node -> topStation;

	if(node -> leftStation != NULL) {
		return maxStation(node -> leftStation);
	}

	while((currentStation != NULL) && (node == currentStation -> leftStation)) {
		node = currentStation;
		currentStation = node -> topStation;
	}
	return currentStation;
}

//Function that retrieves the node with the min higher value of a node of the tree
Station *nextStation(Station *node) {

	Station *currentStation = node -> topStation;

	if(node -> rightStation != NULL) {
		return minStation(node -> rightStation);
	}

	while((currentStation != NULL) && (node == currentStation -> rightStation)) {
		node = currentStation;
		currentStation = node -> topStation;
	}
	return currentStation;
}

//Function that retreives the node of the (sub)tree with the minimum distance value
Station *minStation(Station *node) {

    while (node -> leftStation != NULL) {
        node = node -> leftStation;
    }
    return node;
}

//Function that retreives the node of the (sub)tree with the maximum distance value
Station *maxStation(Station *node) {

    while (node -> rightStation != NULL) {
        node = node -> rightStation;
    }
    return node;
}

//Function that retreives the node of the (sub)tree with the indicated distance value
Station *findStation(Station *node, int distance) {

    while (node != NULL) {
        if (distance == node -> distance) {
            return node;
        } else if (distance < node -> distance) {
            node = node -> leftStation;
        } else {
            node = node -> rightStation;
        }
    }
    return NULL;
}


// A utility function to get maximum of two integers
int max(int a, int b);

// A utility function to get height of the tree
int height(Station *N) {
    if (N == NULL)
        return 0;
    return N->height;
}

// A utility function to get maximum of two integers
int max(int a, int b) {
    return (a > b) ? a : b;
}


Station* newNode(int distance, int carNumber, int carAutonomy[]) {

	Station* station = allocStation();
	if (station == NULL)
	{
		printf ("ERROR in malloc: memoria esaurita!!!: Exit");
		exit(0);

	}
    station ->carsRoot = NULL;
    station ->maxAutonomyCar = NULL;
    station ->numberOfCars = 0;

    for(int i = 0; i < carNumber; i ++) {
    	addCarToStation (station, carAutonomy[i]);
    	station -> numberOfCars ++;
    }

	station->distance = distance;
	station->leftStation = NULL;
	station->rightStation = NULL;
	station->topStation = NULL;
	station->height = 1;

    return (station);
}

Cars* newCars(int carAutonomy) {

	Cars* Cars = allocCars();
	if (Cars == NULL)
	{
		printf ("ERROR in Pool Cars Full: memoria esaurita!!!: Exit");
		exit(0);

	}

	Cars-> autonomy = carAutonomy;
	Cars->leftCar = NULL;
	Cars->rightCar = NULL;
	Cars->topCar = NULL;
	Cars->height = 1; 
	Cars->numberOfCarsSameAutonomy = 1;

    return (Cars);
}


// A utility function to right rotate subtree rooted with y
Station *rightRotate(Station *y) {
	if (y->leftStation == NULL){
		return y;
	}

	Station *x = y->leftStation;
	Station *T2 = x->rightStation;
	Station *yTop = y->topStation;

    // Perform rotation
    x->rightStation = y;
    y->topStation = x;
    y->leftStation = T2;
    if (T2 != NULL)
    	T2->topStation = y;
    x->topStation = yTop;

    // Update heights
    y->height = max(height(y->leftStation), height(y->rightStation)) + 1;
    x->height = max(height(x->leftStation), height(x->rightStation)) + 1;

    // Return new root
    return x;
}

// A utility function to left rotate subtree rooted with x
Station *leftRotate(Station *x) {

	if (x->rightStation == NULL){
		return x;
	}
	Station *y = x->rightStation;
	Station *T2 = y->leftStation;
	Station *xTop = x->topStation;

    // Perform rotation
    y->leftStation = x;
    x->topStation = y;

    x->rightStation = T2;
    if (T2 != NULL)
    	T2->topStation = x;
    y->topStation = xTop;

    //  Update heights
    x->height = max(height(x->leftStation), height(x->rightStation)) + 1;
    y->height = max(height(y->leftStation), height(y->rightStation)) + 1;

    // Return new root
    return y;
}

// Get Balance factor of node N
int getBalance(Station *N) {
    if (N == NULL)
        return 0;
    return height(N->leftStation) - height(N->rightStation);
}

void addingStation(Highway *highway, int stationDistance, int carNumber, int carAutonomy[]){

	Station * currentStation = highway->middleStation;
	while (currentStation != NULL) {
        if (stationDistance < currentStation -> distance) {
            currentStation = currentStation -> leftStation;
        } else if (stationDistance > currentStation -> distance) {
            currentStation = currentStation -> rightStation;
        } else {
        	//Not insertion for an already existent station with the same distance
            printf("non aggiunta\n");
            return;
        }
    }

	Station * retStation;
	retStation = insert (highway->middleStation, stationDistance, carNumber, carAutonomy);
	highway->middleStation = retStation;
    highway -> numberOfStations ++;

	printf("aggiunta\n");
}

Station* insert(Station* station, int stationDistance, int carNumber, int carAutonomy[]) {
	Station* currentStation = station;
	Station* parentStation = NULL;
	Station* newStation;


	while (currentStation != NULL) {
    	parentStation = currentStation;
        if (stationDistance < currentStation -> distance) {
            currentStation = currentStation -> leftStation;
        } else if (stationDistance > currentStation -> distance) {
            currentStation = currentStation -> rightStation;
        } else {
        	//Not insertion for an already existent station with the same distance
            printf("addingStation: non aggiunta\n");
            return NULL;
        }
    }

	newStation = newNode (stationDistance, carNumber, carAutonomy);

	if (parentStation == NULL){

		return newStation;
	}

	if(parentStation -> distance > stationDistance) {
		parentStation -> leftStation = newStation;
	}else if(parentStation -> distance < stationDistance) {
		parentStation -> rightStation = newStation;
	}
	newStation->topStation = parentStation;
    return bilanciamento (newStation);
}

Station* bilanciamento (Station* station){
	if (station == 0){
		return station;
	}

	int stationDistance = station->distance;
	Station * currentStation = station;
	Station * parentStation = currentStation->topStation; 
	Station * grandParentStation = NULL;

	Station **pStation;
	while (parentStation != NULL)
	{
		pStation = NULL;
		if (parentStation->topStation != NULL){
			grandParentStation = parentStation->topStation;
			if (grandParentStation != NULL){
				if (grandParentStation->leftStation == parentStation){
					pStation = &(grandParentStation->leftStation);
				}else if (grandParentStation->rightStation == parentStation){
					pStation = &(grandParentStation->rightStation);
				}else{
					printf ("ERROR insert Station!!!!!!\n");
				}
			}

		}

		parentStation->height = max(height(parentStation->leftStation), height(parentStation->rightStation)) + 1;

	    int balance = getBalance(parentStation);

	    // If this node becomes unbalanced, then there are 4 cases

	    // Left Left Case
	    if (balance > 1 && stationDistance < parentStation->leftStation->distance){
	    	parentStation = rightRotate(parentStation);
	    	if (pStation != NULL)
	    		*pStation = parentStation;
	    }
	    // Right Right Case
	    if (balance < -1 && stationDistance > parentStation->rightStation->distance){
	    	parentStation = leftRotate(parentStation);
	    	if (pStation != NULL){
	    		*pStation = parentStation;
	    	}

	    }

	    // Left Right Case
	    if (balance > 1 && stationDistance > parentStation->leftStation->distance) {
	    	parentStation->leftStation = leftRotate(parentStation->leftStation);
	    	parentStation = rightRotate(parentStation);
	    	if (pStation != NULL)
	    		*pStation = parentStation;
	    }

	    // Right Left Case
	    if (balance < -1 && stationDistance < parentStation->rightStation->distance) {
	    	parentStation->rightStation = rightRotate(parentStation->rightStation);
	    	parentStation = leftRotate(parentStation);
	    	if (pStation != NULL)
	    		*pStation = parentStation;
	    }
		//Going up to the tree
		currentStation = parentStation;
		parentStation = currentStation -> topStation;

	}

    return currentStation;

}


Station *allocStation(void){
	Station * returnStation = NULL;
		returnStation = apPointersToPoolStation[uiCurrentFreeBufferStation];
		uiCurrentFreeBufferStation++;
	return returnStation;
}

void vFreeStation (Station *freedStation){
		uiCurrentFreeBufferStation--;
		apPointersToPoolStation[uiCurrentFreeBufferStation] = freedStation;
}


Cars *allocCars(void){
	Cars * returnCar = NULL;
		returnCar = apPointersToPoolCars[uiCurrentFreeBufferCars];
		uiCurrentFreeBufferCars++;
	return returnCar;
}

void vFreeCars (Cars *freedCars){
		uiCurrentFreeBufferCars--;
		apPointersToPoolCars[uiCurrentFreeBufferCars] = freedCars;
}

void addCarToStation (Station * station, int carAutonomy){
	Cars* carTree = station->carsRoot;
	Cars* currentCar = carTree;
	Cars* parentCar = NULL;
	Cars* newCar;


	while (currentCar != NULL) {
    	parentCar = currentCar;
        if (carAutonomy < currentCar ->autonomy) {
            currentCar = currentCar -> leftCar;
        } else if (carAutonomy > currentCar -> autonomy) {
            currentCar = currentCar -> rightCar;
        } else {
        	//Not insertion for an already existent station with the same distance
        	currentCar->numberOfCarsSameAutonomy++;
            return;
        }
    }

	newCar = newCars (carAutonomy);

	if (parentCar == NULL){
		station->carsRoot = newCar;
		station->maxAutonomyCar = newCar;
		return;
	}

	if (station->maxAutonomyCar->autonomy < newCar->autonomy){
		station->maxAutonomyCar = newCar;
	}


	if(parentCar ->autonomy > carAutonomy) {
		parentCar -> leftCar = newCar;
	}else if(parentCar -> autonomy < carAutonomy) {
		parentCar -> rightCar = newCar;
	}
	newCar->topCar = parentCar;
	station->carsRoot = (Cars *)bilanciamento ((Station*)newCar);

    return;

}

//Function that removes a car from the station
void deletingCarFromTree(Station *station, Cars *carToDelete) {

    //Pointer to the current station of the highway
    Cars *currentCars = carToDelete;
    //Pointer to the parent of the current station of the highway
    Cars *parentCars = carToDelete->topCar;




    if (station->maxAutonomyCar->autonomy == carToDelete->autonomy){
		station->maxAutonomyCar = (Cars*)precStation((Station*)carToDelete);
    }


    //Case of station found
    if ((currentCars->leftCar == NULL) && (currentCars->rightCar == NULL)&&(currentCars->topCar == NULL)){
    	vFreeCars (currentCars);
    	station->carsRoot = NULL;
    }else{
		if ((currentCars->leftCar == NULL) || (currentCars->rightCar == NULL)){
			Cars* newCar;
			if (currentCars->leftCar == NULL){
				newCar = currentCars->rightCar;
			} else {
				newCar = currentCars->leftCar;
			}

			if (parentCars == NULL){
				vFreeCars (currentCars);
				station->carsRoot = newCar;
				newCar->topCar = NULL;

			}else{

				if (currentCars == parentCars->leftCar){
					parentCars->leftCar = newCar;
				}else{
					parentCars->rightCar = newCar;
				}
				if (newCar != NULL){
					newCar->topCar = parentCars;
				}
				vFreeCars (currentCars);
			}
		}else{
			Cars* temp;
			temp = currentCars->rightCar;
			if (currentCars->topCar == NULL){

				temp->topCar = NULL;
				station->carsRoot = temp;
			}else{
				if (currentCars->topCar->rightCar == currentCars)
				{
					currentCars->topCar->rightCar = temp;
					temp->topCar = currentCars->topCar;
				}else{
					currentCars->topCar->leftCar = temp;
					temp->topCar = currentCars->topCar;
				}
			}
			while (temp->leftCar != NULL){
				temp = temp->leftCar;
			}
			temp->leftCar = currentCars->leftCar;
			temp->leftCar->topCar = temp;

			vFreeCars (currentCars);
		}
	}

    return;
}

