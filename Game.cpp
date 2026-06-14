// PROGRAM NAME: Pig Dice Game Project
// DESCRIPTION: A two-player dice game tracking scores across sessions.
// CONCEPTS USED: Primitive types, stream formatting, while loops, 
//                if-else structures, random numbers, and file stream I/O.
// ====================================================================

#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

int main() {
    // --- CHAPTER 4: SEEDING RANDOM NUMBER GENERATOR ---
    srand(static_cast<unsigned int>(time(0)));

    // --- CHAPTER 2: PRIMITIVE DATA TYPES & INITIALIZATION ---
    string player_one_name = "";
    string player_two_name = "";
    int player_one_score = 0;
    int player_two_score = 0;
    int current_turn_total = 0;
    int die_roll = 0;
    char keep_rolling = 'y';

    string high_score_player = "No One";
    int high_score_value = 0;

    // --- CHAPTER 5: FILE INPUT (Reading previous high score) ---
    ifstream score_file_in;
    score_file_in.open("pig_history.txt");
    
    if (score_file_in) {
        getline(score_file_in, high_score_player);
        score_file_in >> high_score_value;
        score_file_in.close();
    } else {
        // Default values if file doesn't exist yet
        high_score_player = "No One";
        high_score_value = 0;
    }

    // --- CHAPTER 2 & 3: BASIC OUTPUT & FORMATTING ---
    cout << "==================================================" << endl;
    cout << "             WELCOME TO THE PIG DICE GAME         " << endl;
    cout << "==================================================" << endl;
    cout << "Current All-Time Record: " << high_score_player 
         << " with " << high_score_value << " points" << endl;
    cout << "--------------------------------------------------" << endl;

    cout << "Enter Player 1 name: ";
    cin >> player_one_name;
    cout << "Enter Player 2 name: ";
    cin >> player_two_name;
    
    cout << "\nMatchup: " << player_one_name << " vs " << player_two_name << "!" << endl;
    cout << "First player to reach 50 points wins." << endl;
    cout << "==================================================\n" << endl;

    // --- CHAPTER 4: MAIN GAME LOOP (Sequence & Repetition) ---
    // Loop runs until one player reaches or exceeds 50 points
    while (player_one_score < 50 && player_two_score < 50) {
        
        // ------------------------------------------------
        // PLAYER 1 TURN
        // ------------------------------------------------
        cout << "--- " << player_one_name << "'s TURN ---" << endl;
        current_turn_total = 0;
        keep_rolling = 'y';
        
        while (keep_rolling == 'y' || keep_rolling == 'Y') {
            // Generate a random number from 1 to 6
            die_roll = (rand() % 6) + 1;
            cout << "Rolled a: " << die_roll << endl;
            
            // --- CHAPTER 3: DECISION STRUCTURES ---
            if (die_roll == 1) {
                cout << "Ouch! You rolled a 1. Turn total lost!" << endl;
                current_turn_total = 0;
                keep_rolling = 'n'; // Ends the turn loop
            } else {
                current_turn_total += die_roll;
                cout << "Current turn total: " << current_turn_total << endl;
                cout << "Potential total score: " << (player_one_score + current_turn_total) << endl;
                cout << "Roll again? (y/n): ";
                cin >> keep_rolling;
            }
        }
        
        player_one_score += current_turn_total;
        cout << "\n=> End of turn. " << player_one_name << "'s Total Score: " << player_one_score << endl;
        cout << "==================================================\n" << endl;
        
        // Check if Player 1 already won to stop Player 2 from rolling
        if (player_one_score >= 50) {
            continue; // Skips Player 2's turn and hits the loop condition to exit
        }

        // ------------------------------------------------
        // PLAYER 2 TURN
        // ------------------------------------------------
        cout << "--- " << player_two_name << "'s TURN ---" << endl;
        current_turn_total = 0;
        keep_rolling = 'y';
        
        while (keep_rolling == 'y' || keep_rolling == 'Y') {
            die_roll = (rand() % 6) + 1;
            cout << "Rolled a: " << die_roll << endl;
            
            if (die_roll == 1) {
                cout << "Ouch! You rolled a 1. Turn total lost!" << endl;
                current_turn_total = 0;
                keep_rolling = 'n';
            } else {
                current_turn_total += die_roll;
                cout << "Current turn total: " << current_turn_total << endl;
                cout << "Potential total score: " << (player_two_score + current_turn_total) << endl;
                cout << "Roll again? (y/n): ";
                cin >> keep_rolling;
            }
        }
        
        player_two_score += current_turn_total;
        cout << "\n=> End of turn. " << player_two_name << "'s Total Score: " << player_two_score << endl;
        cout << "==================================================\n" << endl;
    }

    // --- GAME OVER AND WINNER DETERMINATION ---
    cout << "==================================================" << endl;
    cout << "                    GAME OVER                     " << endl;
    cout << "==================================================" << endl;

    string winner_name = "";
    int winner_score = 0;

    if (player_one_score >= 50) {
        cout << "CONGRATULATIONS! " << player_one_name << " wins with " << player_one_score << " points!" << endl;
        winner_name = player_one_name;
        winner_score = player_one_score;
    } else {
        cout << "CONGRATULATIONS! " << player_two_name << " wins with " << player_two_score << " points!" << endl;
        winner_name = player_two_name;
        winner_score = player_two_score;
    }

    // --- CHAPTER 5: FILE OUTPUT (Saving a new high score) ---
    if (winner_score > high_score_value) {
        cout << "\nNEW ALL-TIME RECORD! " << winner_name << " beat the old record of " << high_score_value << "!" << endl;
        
        ofstream score_file_out;
        score_file_out.open("pig_history.txt");
        
        if (score_file_out) {
            score_file_out << winner_name << endl;
            score_file_out << winner_score << endl;
            score_file_out.close();
            cout << "New high score successfully saved to pig_history.txt" << endl;
        }
    } else {
        cout << "\nThe all-time record remains unbroken." << endl;
    }

    cout << "================================================--" << endl;
    cout << "Thank you for playing!" << endl;

    return 0;
}
