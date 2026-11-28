#include <iostream>
using namespace std;

// Check primality via trial division up to sqrt(num)
bool isPrime(long long num){
    if(num <= 1) return false;

    for(long long i = 2; i * i <= num; i++){
        if(num % i == 0){
            return false;
        }
    }

    return true;
}

// Run Collatz trajectory and track metrics for a prime starting value
void processCollatz(long long n){
    long long original = n;
    int steps = 0;
    int stepsBelowN = -1;
    long long maxHeight = n;
    cout << "Prime N = " << n << ":\nSequence: ";

    // Iterate Collatz sequence until reaching 1
    while(n > 1){
        if(n % 2 == 0){
            n = n / 2;
        } else {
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

        // Record first step where trajectory drops below original
        if(stepsBelowN == -1 && n < original){
            stepsBelowN = steps;
        }
    }
    cout << "\n";

    // Print step count, drop-below threshold, and maximum height
    cout << "Number of steps: " << steps << endl;
    if(stepsBelowN != -1){
        cout << "Steps to drop below initial: " << stepsBelowN << endl;
    } else {
        cout << "Steps to drop below initial: N/A" << endl;
    }
    cout << "Max height reached: " << maxHeight << "\n" << endl;
}

int main(){
    // Read and validate how many primes to evaluate
    long long totalPrimesNeeded;
    cout << "Enter the number of primes to check: ";
    cin >> totalPrimesNeeded;
    if(totalPrimesNeeded <= 0){
        cout << "Please enter a positive integer greater than 0." << endl;
        return 1;
    }

    cout << "\n--- Evaluating Collatz for the first " << totalPrimesNeeded << " primes ---\n" << endl;

    // Iterate integers from 2 until totalPrimesNeeded primes are processed
    long long primesFound = 0;
    long long currentNumber = 2;
    while(primesFound < totalPrimesNeeded){
        if(isPrime(currentNumber)){
            processCollatz(currentNumber);
            primesFound++;
        }
        currentNumber++;
    }

    return 0;
}