#include <iostream>
using namespace std;

int main(){
    // Read and validate initial positive input
    long long int n;
    int steps = 0;
    int stepsBelowN = -1;
    cout << "Enter a number: ";
    cin >> n;
    if(n <= 0){
        cout << "Please enter a positive integer." << endl;
        return 1;
    }

    // Store initial value and initialize tracking metrics
    const long long int initialN = n;
    long long int maxHeight = n;
    cout << n << ": ";

    // Iterate Collatz trajectory until reaching 1
    while(n > 1){
        if(n % 2 == 0){
            n = n / 2;
        }
        else{
            n = 3 * n + 1;
        }

        // Update peak trajectory height
        if(n > maxHeight){
            maxHeight = n;
        }

        // Print current step in sequence
        if(steps > 0){
            cout << ", ";
        }
        cout << n;
        steps++;

        // Record first step where trajectory drops below initialN
        if(stepsBelowN == -1 && n < initialN){
            stepsBelowN = steps;
        }
    }
    cout << "\n";

    // Output summary statistics
    cout << "Number of steps: " << steps << endl;
    if(stepsBelowN != -1){
        cout << "Steps to drop below " << initialN << ": " << stepsBelowN << endl;
    }else{
        cout << "Steps to drop below " << initialN << ": N/A" << endl;
    }
    cout << "Maximum height reached: " << maxHeight << endl;

    return 0;
}