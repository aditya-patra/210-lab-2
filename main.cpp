#include <iostream>
#include <array>
#include <time.h>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

class Race {
    int myarray[4] = { 1, 2, 3, 4};

public:

    // constructor
    Race() {
        // set the seed
        // you need to get the seed otherwise you keep
        // getting the same result, and you only set the
        // seed once, so in the constructor is a good place
        srand (time(NULL));
    }

    // run the imaginary race
    void readysetgo() {

        int n = sizeof(myarray)/sizeof(myarray[0]) ;

        // Loop over array.
        for (int i = 0; i < n; i++) {
            // Get a random index of the array past the current index.
            // ... The argument is an exclusive bound.
            //     It will not go past the array's end.
            int randomValue = i + ( rand() % (n - i) );
            // Swap the random element with the present element.
            int randomElement = myarray[randomValue];
            myarray[randomValue] = myarray[i];
            myarray[i] = randomElement;
        }
    } // end shuffle

    int first() {
        return myarray[0];
    }
    int second() {
        return myarray[1];
    }
    int third() {
        return myarray[2];
    }
    // comment out this method if you only have three
    // horses since it would crash the program
    int fourth() {
        return myarray[3];
    }

};

vector<string> SplitWords(string str)
{
    istringstream iss(str);
    vector<string> v;
    while (iss >> str)
    {
        v.push_back(str);
        //cout << str << endl;
    }
    return v;
}

bool EXACTA(vector<string> word_lst, array<int,4> horse_lst){
    return (to_string(horse_lst[0]) == word_lst[1] && to_string(horse_lst[1]) == word_lst[2]);
}

bool EXACTABOX(vector<string> word_lst, array<int,4> horse_lst){
        return ((to_string(horse_lst[0]) == word_lst[1] && to_string(horse_lst[1]) == word_lst[2]) || (to_string(horse_lst[0]) == word_lst[2] && to_string(horse_lst[1]) == word_lst[1]));
};

bool TRIFECTA(vector<string> word_lst, array<int,4> horse_lst){
    return (to_string(horse_lst[0]) == word_lst[1] && to_string(horse_lst[1]) == word_lst[2] && to_string(horse_lst[2]) == word_lst[3]);
};

bool TRIFECTABOX(vector<string> word_lst, array<int,4> horse_lst){
    bool isTrue=false;
    if(to_string(horse_lst[0]) == word_lst[1] || to_string(horse_lst[0]) == word_lst[2] || to_string(horse_lst[0]) == word_lst[3]){
        if(to_string(horse_lst[1]) == word_lst[1] || to_string(horse_lst[1]) == word_lst[2] || to_string(horse_lst[1]) == word_lst[3]){
            if(to_string(horse_lst[2]) == word_lst[1] || to_string(horse_lst[2]) == word_lst[2] || to_string(horse_lst[2]) == word_lst[3]){
                isTrue=true;
            }
        }
    }
    return isTrue;
};

int main()
{
    Race r;
    array<int,4> horses;
    vector<string> words;
    int money = 200, money_earned;
    char input[80];
    cout << "Welcome to the races!" << endl;
    cout << "CHEATING ENABLED" << endl;
    while(true) {
        //racing
        r.readysetgo();
        horses[0] = r.first();
        horses[1] = r.second();
        horses[2] = r.third();
        horses[3] = r.fourth();
        //giving options
        cout << "Options: " << endl;
        cout << "1: EXACTA: $15 dollars to place bet - guess exact number for 1st and 2nd place - $150 prize" << endl;
        cout << "2: EXACTABOX: $10 dollars to place bet - guess numer for 1st and 2nd place - $100 prize" << endl;
        cout << "3: TRIFECTA: $20 dollars to place bet - guess exact number for 1st, 2nd, and 3rd place - $250 prize" << endl;
        cout << "4: TRIFECTABOX: $18 dollars to place bet - guess number for 1st, 2nd, and 3rd place - $180 prize" << endl;
        cout << "Other options: 'Cash' 'Quit'" << endl;
        cout << "Horses in order from winner to loser: " << horses[0] << ", " << horses[1] << ", " << horses[2] << ", " << horses[3] << endl;
        cout << "Enter name of bet and numbers for horses: " << endl;
        //user input and input formatting
        cin.getline(input, 80);
        words = SplitWords(input);
        //cout << words[0] << ", " << words[1] << ", " << words[2] << endl;
        //checking input type and race outcome
        if(words[0] == "EXACTA"){
            money -= 15;
            if(EXACTA(words, horses)){
                cout << "Exacta won!" << endl;
                money += 150;
            }else{
                cout << "Exacta lost" << endl << endl;
            }
        }else if(words[0] == "EXACTABOX"){
            money -= 10;
            if(EXACTABOX(words, horses)){
                cout << "ExactaBox won!" << endl;
                money += 100;
            }else{
                cout << "ExactaBox lost" << endl << endl;
            }
        }else if(words[0] == "TRIFECTA"){
            money -= 20;
            if(TRIFECTA(words, horses)){
                cout << "Trifecta won!" << endl;
                money += 250;
            }else{
                cout << "Trifecta lost" << endl << endl;
            }
        }else if(words[0] == "TRIFECTABOX"){
            money -= 18;
            if(TRIFECTABOX(words, horses)){
                cout << "TrifectaBox won!" << endl;
                money += 180;
            }else{
                cout << "TrifectaBox lost" << endl << endl;
            }
        }else if(words[0] == "Cash"){
            cout << "Balance: " << money << endl;
        }else{
            break;
        }
    }
    money_earned = money - 200;
    cout << "Money earned: " << money_earned;
    return 0;
}
