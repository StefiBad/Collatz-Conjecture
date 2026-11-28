#include <iostream>
using namespace std;

// Advance Collatz sequence until reaching a power of two and report results
void processCollatz(unsigned long long n){
    unsigned long long original = n;
    int steps = 0;

    // Check power-of-two condition via bitwise test (n & (n - 1)) == 0
    while((n & (n - 1)) != 0){
        if(n % 2 == 0){
            n = n / 2;
        }else{
            n = 3 * n + 1;
        }
        steps++;
    }

    // Compute base-2 exponent from trailing zero bits
    int exponent = __builtin_ctzll(n);

    // Output first power of two reached and step summary
    cout << "N = " << original << ": ";
    cout << "The first power of 2 reached is " << n << " (2^" << exponent << ")" << endl;
    if(steps > 0){
        cout << "(" << steps << " steps)\n" << endl;
    }
    else{
        cout << "It's a power of 2 already!\n" << endl;
    }
}

int main(){
    // Read upper bound and run analysis across 1..lim
    int lim;
    cout << "Enter the limit for the number to calculate the first power of 2 for: ";
    cin >> lim;

    for(int k = 1; k <= lim; k++){
        processCollatz(k);
    }

    return 0;
}