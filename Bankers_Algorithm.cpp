#include <fstream>
#include <sstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>

#define NUMBER_OF_CUSTOMERS 5
#define NUMBER_OF_RESOURCES 4

using namespace std;

string input_file_name = "input_file.txt"; 

/* the available amount of each resource */
int available[NUMBER_OF_RESOURCES];
 
/*the maximum demand of each customer */
int maximum[NUMBER_OF_CUSTOMERS][NUMBER_OF_RESOURCES];
 
/* the amount currently allocated to each customer */
int allocation[NUMBER_OF_CUSTOMERS][NUMBER_OF_RESOURCES];
 
/* the remaining need of each customer */
int need[NUMBER_OF_CUSTOMERS][NUMBER_OF_RESOURCES];

int request_resources(int customer_num, int request[]);
 
void release_resources(int customer_num, int release[]);

void print_info();

void print_request(int customer_num, int request[]);

bool override_request(int customer_num, int request[]);

//The switches to determine whether 
bool displayPath = false;
bool displayDeadlocks = false;
bool displayMissing = false;

//This is to stop the default output of request resources since we can't return different values
bool safestate = false;

int completedCustomers[NUMBER_OF_CUSTOMERS] = {0};

int main(int argc, char** argv) {
    
    //cout << "Begin\n";
    //print_info();
    
    //This sets the initial values to the arguments provided or to 10.
    for (int i = 0; i < argc-1; ++i){
        available[i] = atoi(argv[i+1]);
    }
    for (int i = argc-1; i < NUMBER_OF_RESOURCES; ++i){
        available[i] = 10;
    }
    
    //cout << "Args processed\n";
    //print_info();
    
    ifstream file(input_file_name.c_str());

    if (file.is_open()) {
        string line;
        int customer_index = 0;
        while (getline(file, line)) {
            //cout << "Line: " << line << endl;
            if (customer_index >= NUMBER_OF_CUSTOMERS){
                //Break early to avoid corrupting memory if the file does not end as it's supposed to.
                break;
            }
            else if (line.size() == 0){
                //This checks 
                cerr << "Invalid number of customers specified in file" << endl;
                return 1;
            }
            
            //The file is parsed line by line based on the commas.
            int comma = line.find(",");
            int customer_resource;
            
            for (int i = 0; i < NUMBER_OF_RESOURCES - 1; ++i){
                stringstream id_ss(line.substr(0, comma));
                id_ss >> maximum[customer_index][i];
                //cout << allocation[customer_index][i];

                line = line.substr(comma+1, string::npos);
                comma = line.find(",");
                if (line.size() == 0){
                    cerr << "Invalid number of resources specified in file" << endl;
                    return 1;
                }
            }
            stringstream id_ss(line);
            id_ss >> maximum[customer_index][NUMBER_OF_RESOURCES - 1];
            //cout << allocation[customer_index][NUMBER_OF_RESOURCES - 1];
            ++customer_index;
            //print_info();

        }
        
        file.close();
    } else {
        cerr << "Error opening file" << endl;
        return 1;
    }
    
    //cout << "Lines parsed\n";
    //print_info();
    
    cout << "Welcome to the Banker's Algorithm Program.\n"
        << "Please enter one of the following commands followed by any applicable arguments\n"
        << "[RQ, RL, PR, OR, DD, DP, DM, SS, *]\n";

    while (true){
        
        cout << "Please enter a command:\n";
        
        string line;
        int services[NUMBER_OF_RESOURCES] = {0};
        getline(cin >> ws, line);
        
        int space = line.find(" ");
        int service;
        
        //Read the first command
        stringstream id_ss(line.substr(0, space));
        if (id_ss.str() == "RQ"){
            service = 0;
        }
        else if (id_ss.str() == "RL"){
            service = 1;
        }
        else if (id_ss.str() == "PR"){
            service = 2;
        }
        else if (id_ss.str() == "OR"){
            service = 3;
        }
        else if (id_ss.str() == "*"){
            print_info();
            continue;

        }
        else if (id_ss.str() == "DD"){
            displayDeadlocks = !displayDeadlocks;
            if (!displayDeadlocks)
                cout << "No longer displaying status of deadlocks.\n";
            else
                cout << "Now displaying status of deadlocks.\n";
            continue;
        }
        else if (id_ss.str() == "DP"){
            displayPath = !displayPath;
            if (!displayPath)
                cout << "No longer displaying the path to completion in a safe system.\n";
            else
                cout << "Now displaying the path to completion in a safe system.\n";
            continue;
        }
        else if (id_ss.str() == "DM"){
            displayMissing = !displayMissing;
            if (!displayMissing)
                cout << "No longer displaying the missing resources needed to break a deadlock.\n";
            else
                cout << "Now displaying the missing resources needed to break a deadlock.\n";
            continue;
        }

        else if (id_ss.str() == "SS"){
            int request[NUMBER_OF_RESOURCES] = {0};
            safestate = true;
            if (request_resources(0, request) == 0){
                cout << "The system is safe.\n";
            }
            else{
                cout << "The system is unsafe.\n";
            }
            safestate = false;
            continue;
        }
        else {
    
            cout << "Invalid command inputed. Accepting RQ, RL, PR, OR, DD, DP, DM, SS, and *" << endl;
            continue;
            
        }
        
        //If the block was not continued, then read the arguments of the command. 
        int customer_index;

        //The first command will always be a customer ID.
        line = line.substr(space+1, string::npos);

        if (line.size() == 0){
            cout << "Invalid customer ID" << endl;
            continue;
        }
        
        space = line.find(" ");
        stringstream id_ss2(line.substr(0, space));
        id_ss2 >> customer_index;

        if (customer_index >= NUMBER_OF_CUSTOMERS || customer_index < 0){
            cout << "Invalid customer ID" << endl;
            continue;
        }
        
        line = line.substr(space+1, string::npos);
        
        //Then read the resources
        for (int i = 0; i < NUMBER_OF_RESOURCES - 1; ++i){
            space = line.find(" ");
            stringstream id_ss(line.substr(0, space));
            id_ss >> services[i];

            line = line.substr(space+1, string::npos);

            if (line.size() == 0){
                cout << "Invalid number of resources specified in line" << endl;
                break;
            }
        }
        if (line.size() > 0){
            stringstream id_ss(line);
            id_ss >> services[NUMBER_OF_RESOURCES - 1];
            
        }
        else{
            continue;
        }
        //Finally switch on each service as specified earlier.
        switch(service){
            case 0:
                //Run the request resource function. If successful, fulfill the request.
                if (request_resources(customer_index, services) == 0){
                    bool terminatable = true;
                    
                    cout << "Request Accepted.\n";
                    
                    for (int i = 0; i < NUMBER_OF_RESOURCES; ++i){
                        available[i] -= services[i];
                        allocation[customer_index][i] += services[i];
                        if (allocation[customer_index][i] != maximum[customer_index][i]){
                            terminatable = false;
                        }
                    }
                    //If a process is completed, put the allocated values back in available.
                    if (terminatable){
                        cout << "Customer " << customer_index << " Process Terminated.\n";
                        //Set the customer to complete
                        completedCustomers[customer_index] = -1;
                        for (int i = 0; i < NUMBER_OF_RESOURCES; ++i){
                            available[i] += allocation[customer_index][i];
                        }

                        //Check if program is complete
                        bool programComplete = true;
                        for (int c = 0; c < NUMBER_OF_CUSTOMERS; ++c){
                            if (completedCustomers[c] == 0)
                                programComplete = false;
                        }
                        if (programComplete){
                            //End the program
                            cout << "Every customer's process has terminated. Simulation Program is completed.\n";
                            return 0;
                        }
                    }
                }
                break;
            case 1:
                release_resources(customer_index, services);
                break;
            case 2:
                print_request(customer_index, services);
                break;
            case 3:
                //End the program if the program is complete
                if (override_request(customer_index, services)){
                    cout << "Every customer's process has terminated. Simulation Program is completed.\n";
                    return 0;
                }
                break;
            default:
                //This should never run but it's for error handling.
                cerr << "Invalid Service." << endl;
        }

        
    }
    
    return 0;
}


int request_resources(int customer_num, int request[]){
    //First check the preliminary checks    
    for(int i = 0; i < NUMBER_OF_RESOURCES; ++i){
        if(request[i] > available[i]){
            cout << "Request Denied! Request is greater than available resources.\n";
            return -1;
        }
        if (request[i] > (maximum[customer_num][i] - allocation[customer_num][i])){
            cout << "Request Denied! Request is greater than need.\n";
            return -1;
        }
            
    }
    
    //Then calculate need. Need can always be manipulated here since the print functions don't use need
    for(int j = 0; j < NUMBER_OF_CUSTOMERS; ++j){
        for(int i = 0; i < NUMBER_OF_RESOURCES; ++i)
            need[j][i] = maximum[j][i] - allocation[j][i];
    }
    
    //Temporary Available Array in case the state is unsafe.
    int tempAvailable[NUMBER_OF_RESOURCES];
    
    //Track which customers are not complete
    vector<int> customerComplete(NUMBER_OF_CUSTOMERS);
    int sometemp = 0;
    //Check if a customer is terminated. If so, increment the count of the completed customers
    for (int i = 0; i < NUMBER_OF_CUSTOMERS; ++i){
        bool not_terminated = (completedCustomers[i] == 0);
        /*
        for(int j = 0; j < NUMBER_OF_RESOURCES; j++){
            if (need[i][j] != 0){
                not_terminated = true;
            }
        }
        */    
        if (not_terminated)    
            customerComplete[i - sometemp] = i;
        else
            ++sometemp;
    }
    
    //Remove the request from the arrays
    for(int i = 0; i < NUMBER_OF_RESOURCES; ++i){
        need[customer_num][i] -= request[i];
        tempAvailable[i] = available[i] - request[i];
    }
    
    //Needed only for Display Path, to store the order of completion
    int path_of_customers[NUMBER_OF_CUSTOMERS-sometemp];

    //Run the custom Banker's Algorithm. This for loop runs for every not completed customer
    for (int terminated = sometemp; terminated < NUMBER_OF_CUSTOMERS; ++terminated){
        bool customer_passed = false;
        
        //This loop runs through every not completed customer
        for (int i = 0; i < NUMBER_OF_CUSTOMERS-terminated; ++i){
            int index = customerComplete[i];

            //cout << "Customer: " << index << endl;

            bool completable = true;

            //This checks every resource to see if it's completable
            for(int j = 0; j < NUMBER_OF_RESOURCES; ++j){
                //cout << need[index][j] << " " << tempAvailable[j] << endl;
                if (need[index][j] > tempAvailable[j]){
                    completable = false;
                    break;
                }
            }
            if (completable){
                //Put the allocated resources back into the available resource pool
                for(int j = 0; j < NUMBER_OF_RESOURCES; ++j){
                    tempAvailable[j] += allocation[index][j];
                    if (index == customer_num){
                        tempAvailable[j] += request[j];
                    }
                }
                //Remove the completed customer from the array
                customerComplete.erase(customerComplete.begin()+i);
                customer_passed = true;
                path_of_customers[terminated-sometemp] = index;
                break;
            }
        }
        //If a customer was not able to be completed through any run through, this means not safe
        if (!customer_passed){
            //If display missing is toggled
            if (displayMissing){
                for(vector<int>::iterator d = customerComplete.begin(); d != customerComplete.end(); ++d){
                    cout << "Customer " << *d << " is missing the following resources: \n";
                    char resource = 'A';
                    for (int k = 0; k < NUMBER_OF_RESOURCES; ++k){
                        cout << "\t" << char(resource + k); 
                    }
                    cout << endl;
                    for (int k = 0; k < NUMBER_OF_RESOURCES; ++k){
                        int tempK = need[*d][k] - tempAvailable[k];
                        if (tempK > 0) 
                            cout << "\t" << tempK; 
                        else 
                            cout << "\t" << 0; 
                    }
                    cout << endl;
                }
            }
            //If display missing isn't toggled and display deadlocks is toggled
            else if (displayDeadlocks){    
                for(vector<int>::iterator d = customerComplete.begin(); d != customerComplete.end(); ++d){
                    cout << "Customer " << *d << " is deadlocked.\n";
                }
            }
            //Is request resources is being ran from its command
            if (!safestate)
                cout << "Request Denied! System cannot be left in a safe state.\n";
            return -1;
        }
    }
    
    //If every customer can be completed, return 0 and print out the path if toggled.
    if (displayPath && (NUMBER_OF_CUSTOMERS-sometemp > 0)){
        cout << "Path exists from: C" << path_of_customers[0];
        for(int k = 1; k < NUMBER_OF_CUSTOMERS-sometemp; k++){
            cout << ", C" << path_of_customers[k];
        }
        cout << endl;
    }

    return 0;
}
 
void release_resources(int customer_num, int release[]){
    //Check if resources can be released
    if (completedCustomers[customer_num] == -1){
        cout << "Process has already released all its resources.\n";
        return;
    }
    for(int i = 0; i < NUMBER_OF_RESOURCES; ++i)
        if (release[i] > allocation[customer_num][i]){
            cout << "Resources allocated cannot go negative!\n";
            return;
        }
    //Release resources
    for(int i = 0; i < NUMBER_OF_RESOURCES; ++i){
        allocation[customer_num][i] -= release[i];
        available[i] += release[i];
    }
    cout << "Resources released.\n";

}

void print_info(){
    cout << "\tAvailable\n";
    char resource = 'A';
    for(int i = 0; i < NUMBER_OF_RESOURCES; ++i)
        cout << "\t" << char(resource + i);
    cout << "\nFree";
    for(int i = 0; i < NUMBER_OF_RESOURCES; ++i)
        cout << "\t" << available[i];

    cout << "\n\n\tMaximum\n";
    for(int i = 0; i < NUMBER_OF_RESOURCES; ++i)
        cout << "\t" << char(resource + i);
    for(int j = 0; j < NUMBER_OF_CUSTOMERS; ++j){
        cout << "\nC" << j;
        for(int i = 0; i < NUMBER_OF_RESOURCES; ++i)
            cout << "\t" << maximum[j][i];
    }

    cout << "\n\n\tAllocation\n";
    for(int i = 0; i < NUMBER_OF_RESOURCES; ++i)
        cout << "\t" << char(resource + i);
    for(int j = 0; j < NUMBER_OF_CUSTOMERS; ++j){
        cout << "\nC" << j;
        bool completed = (completedCustomers[j] == -1);
        //Check if the customer is completed. If so, allocation is printed as 0.
        /*
        for(int i = 0; i < NUMBER_OF_RESOURCES; ++i){
            if (maximum[j][i] != allocation[j][i])
                completed = false;
        }
        */
        for(int i = 0; i < NUMBER_OF_RESOURCES; ++i){
            if (completed)
                cout << "\t" << 0;
            else
                cout << "\t" << allocation[j][i];
        }    
    }

    //Need is always max - alloc in this scenario, which saves us from making another array in the request.
    cout << "\n\n\tNeed\n";
    for(int i = 0; i < NUMBER_OF_RESOURCES; ++i)
        cout << "\t" << char(resource + i);
    for(int j = 0; j < NUMBER_OF_CUSTOMERS; ++j){
        cout << "\nC" << j;
        for(int i = 0; i < NUMBER_OF_RESOURCES; ++i)
            cout << "\t" << maximum[j][i] - allocation[j][i];
    }
    
    cout << endl << endl;
}

//This function prints the theoretical state after a request
void print_request(int customer_num, int request[]){
    
    //Make preliminary checks
    for(int i = 0; i < NUMBER_OF_RESOURCES; ++i){
        
        if (request[i] > (maximum[customer_num][i] - allocation[customer_num][i])){
            cout << "Print Request Denied! Request is greater than need.\n";
            return;
        }
        if(request[i] > available[i]){
            cout << "Print Request Denied! Request is greater than available resources.\n";
            return;
        }
            
    }
    
    //Set the values to where they would be after a request
    for(int j = 0; j < NUMBER_OF_CUSTOMERS; ++j){
        for(int i = 0; i < NUMBER_OF_RESOURCES; ++i)
            need[j][i] = maximum[j][i] - allocation[j][i];
    }
    
    int tempAvailable[NUMBER_OF_RESOURCES];

    for(int i = 0; i < NUMBER_OF_RESOURCES; ++i){
        //cout << request[i];
        need[customer_num][i] -= request[i];
        tempAvailable[i] = available[i] - request[i];
    }

    //Print them similarily to before. Note some values are changed since the values won't be updated afterwards.
    cout << "\tAvailable\n";
    char resource = 'A';
    for(int i = 0; i < NUMBER_OF_RESOURCES; ++i)
        cout << "\t" << char(resource + i);
    cout << "\nFree";
    for(int i = 0; i < NUMBER_OF_RESOURCES; ++i)
        cout << "\t" << tempAvailable[i];

    cout << "\n\n\tMaximum\n";
    for(int i = 0; i < NUMBER_OF_RESOURCES; ++i)
        cout << "\t" << char(resource + i);
    for(int j = 0; j < NUMBER_OF_CUSTOMERS; ++j){
        cout << "\nC" << j;
        for(int i = 0; i < NUMBER_OF_RESOURCES; ++i)
            cout << "\t" << maximum[j][i];
    }

    cout << "\n\n\tAllocation\n";
    for(int i = 0; i < NUMBER_OF_RESOURCES; ++i)
        cout << "\t" << char(resource + i);
    for(int j = 0; j < NUMBER_OF_CUSTOMERS; ++j){
        cout << "\nC" << j;
        for(int i = 0; i < NUMBER_OF_RESOURCES; ++i){
            if (completedCustomers[j] != -1)
                cout << "\t" << maximum[j][i] - need[j][i];
            else
                cout << "\t" << 0;
        }
            
    }

    cout << "\n\n\tNeed\n";
    for(int i = 0; i < NUMBER_OF_RESOURCES; ++i)
        cout << "\t" << char(resource + i);
    for(int j = 0; j < NUMBER_OF_CUSTOMERS; ++j){
        cout << "\nC" << j;
        for(int i = 0; i < NUMBER_OF_RESOURCES; ++i)
            cout << "\t" << need[j][i];
    }
    
    cout << endl << endl;
    
}

//This function overrides the safery check. It runs everything a request_resource call would do 
//as if the state was safe and there was no safety check.
bool override_request(int customer_num, int request[]){
    
    //Preliminary checks
    for(int i = 0; i < NUMBER_OF_RESOURCES; ++i){
        
        if (request[i] > (maximum[customer_num][i] - allocation[customer_num][i])){
            cout << "Override Request Denied! Request is greater than need.\n";
            return false;
        }
        if(request[i] > available[i]){
            cout << "Override Request Denied! Request is greater than available resources.\n";
            return false;
        }
            
    }
    
    //Set the values to where we need them to be
    for(int j = 0; j < NUMBER_OF_CUSTOMERS; ++j){
        for(int i = 0; i < NUMBER_OF_RESOURCES; ++i)
            need[j][i] = maximum[j][i] - allocation[j][i];
    }
    
    int tempAvailable[NUMBER_OF_RESOURCES];

    bool terminatable = true;
    
    //Update the global variables as well, as if the request was safe.
    for (int i = 0; i < NUMBER_OF_RESOURCES; ++i){
        need[customer_num][i] -= request[i];
        available[i] -= request[i];
        allocation[customer_num][i] += request[i];
        if (allocation[customer_num][i] != maximum[customer_num][i]){
            terminatable = false;
        }
    }
    
    if (terminatable){
        cout << "Customer " << customer_num << " Process Terminated.\n";
        //Set the customer to complete
        completedCustomers[customer_num] = -1;
        for (int i = 0; i < NUMBER_OF_RESOURCES; ++i){
            available[i] += allocation[customer_num][i];
            //allocation[customer_index][i] = maximum[customer_index][i];
        }

        //Check if program is complete
        bool programComplete = true;
        for (int c = 0; c < NUMBER_OF_CUSTOMERS; ++c){
            if (completedCustomers[c] == 0)
                programComplete = false;
        }
        return programComplete;
    }
    return false;
}