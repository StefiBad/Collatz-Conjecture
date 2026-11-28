#include <iostream>
#include <vector>
#include <set>
using namespace std;

int main(){
    // Read and validate initial value and reverse step count
    long long int n;
    int steps, option;
    cout << "Enter an initial number: ";
    cin >> n;
    if(n <= 0){
        cout << "Please enter a positive integer." << endl;
        return 1;
    }
    cout << "Enter a number of reverse steps: ";
    cin >> steps;
    if(steps <= 0){
        cout << "Please enter a positive integer." << endl;
        return 1;
    }

    // Select branching strategy
    cout << "Do you want to focus on multiplying n only by 2 (option 1) or reverse 3n + 1 when possible (option 2)? (Select 1 or 2): ";
    cin >> option;

    // Initialize pruning filters and pattern state for reverse 3n + 1 branches
    set<int> ignoredPositions;
    set<long long int> ignoredValues;
    int encounterCount = 0;
    vector<int> pattern;
    bool usePattern = false;

    if(option == 2){
        // Configure encounter positions to skip (n - 1) / 3
        int numPositionsToSkip;
        cout << "How many encounter positions do you want to skip? (0 for none): ";
        cin >> numPositionsToSkip;
        if(numPositionsToSkip > 0){
            cout << "Enter the " << numPositionsToSkip << " positions (separated by spaces): ";
            for(int i = 0; i < numPositionsToSkip; i++){
                int pos;
                cin >> pos;
                ignoredPositions.insert(pos);
            }
        }

        // Configure specific n values to skip (n - 1) / 3
        int numValuesToSkip;
        cout << "How many specific n values do you want to skip (n-1)/3 for? (0 for none): ";
        cin >> numValuesToSkip;
        if(numValuesToSkip > 0){
            cout << "Enter the " << numValuesToSkip << " values (separated by spaces): ";
            for(int i = 0; i < numValuesToSkip; i++){
                long long int val;
                cin >> val;
                ignoredValues.insert(val);
            }
        }

        // Optionally configure repeating binary pattern for valid encounters (n % 6 == 4)
        char usePatternChoice;
        cout << "Do you want to enable a custom binary pattern for valid encounters (n % 6 == 4)? (y/n): ";
        cin >> usePatternChoice;
        if(usePatternChoice == 'y' || usePatternChoice == 'Y'){
            usePattern = true;
            int patternLength;
            cout << "Enter pattern length: ";
            cin >> patternLength;
            cout << "Enter " << patternLength << " binary values (1 to take (n-1)/3, 0 to force 2n): ";
            for(int i = 0; i < patternLength; i++){
                int val;
                cin >> val;
                pattern.push_back(val);
            }
        }
    }

    cout << n << ": ";

    // Generate reverse sequence over requested number of steps
    while(steps > 0){
        if(option == 1){
            n *= 2;
            cout << n;
            if(steps > 1){
                cout << ", ";
            }
            else{
                cout << ".";
            }
            steps--;
        }else if(option == 2){
            // Check inverse 3n + 1 eligibility condition
            if(n % 6 == 4){
                encounterCount++;
                bool allowByPattern = true;
                if(usePattern && !pattern.empty()){
                    int patternIndex = (encounterCount - 1) % pattern.size();
                    allowByPattern = (pattern[patternIndex] == 1);
                }
                bool isIgnoredPosition = (ignoredPositions.find(encounterCount) != ignoredPositions.end());
                bool isIgnoredValue = (ignoredValues.find(n) != ignoredValues.end());

                // Apply (n - 1) / 3 unless filtered out; otherwise fallback to 2n
                if(isIgnoredPosition || isIgnoredValue || !allowByPattern){
                    n *= 2;
                }else{
                    n = (n - 1) / 3;
                }
            }
            else{
                n *= 2;
            }

            cout << n;
            if(steps > 1){
                cout << ", ";
            }
            else{
                cout << ".";
            }
            steps--;
        }else{
            // Re-prompt if an invalid option was entered
            cout << "Invalid option!";
            cout << "Do you want to focus on multiplying n only by 2 (option 1) or reverse 3n + 1 when possible (option 2)? (Select 1 or 2): ";
            cin >> option;
        }
    }

    cout << "\n";
    return 0;
}