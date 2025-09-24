#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <algorithm>
#include <string>

using namespace std;

struct Card {
    string rank;
    string suit;
    int value = 0;
};

vector<Card> createDeck() {
    vector<Card> deck;
    string suits[] = { "Hearts", "Diamonds", "Clubs", "Spades" };
    string ranks[] = { "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A" };

    for (string suit : suits) {
        for (string rank : ranks) {
            Card card;
            card.rank = rank;
            card.suit = suit;
            if (rank == "J" || rank == "Q" || rank == "K")
                card.value = 10;
            else if (rank == "A")
                card.value = 11;
            else
                card.value = stoi(rank);
            deck.push_back(card);
        }
    }
    return deck;
}

void shuffleDeck(vector<Card>& deck) {
    srand(static_cast<unsigned int>(time(0)));
    random_shuffle(deck.begin(), deck.end());
}

void printHand(const vector<Card>& hand, bool hideFirst = false) {
    for (size_t i = 0; i < hand.size(); i++) {
        if (i == 0 && hideFirst) {
            cout << "[Hidden Card], ";
        }
        else {
            cout << "[" << hand[i].rank << " of " << hand[i].suit << "], ";
        }
    }
    cout << endl;
}

int calculateHandValue(const vector<Card>& hand) {
    int total = 0, aces = 0;
    for (const Card& card : hand) {
        total += card.value;
        if (card.rank == "A") aces++;
    }
    while (total > 21 && aces > 0) {
        total -= 10;
        aces--;
    }
    return total;
}

bool isPair(const vector<Card>& hand) {
    return hand.size() == 2 && hand[0].value == hand[1].value;
}

Card dealCard(vector<Card>& deck) {
    Card card = deck.back();
    deck.pop_back();
    //cout << "Dealt card: [" << card.rank << " of " << card.suit << "]\n";
    return card;
}

void dealerPlay(vector<Card>& deck, vector<Card>& dealerHand) {
    while (calculateHandValue(dealerHand) < 17) {
        cout << "Dealer hits...\n";
        dealerHand.push_back(dealCard(deck));
    }
}

void playBlackjack() {
    int credits = 1000;

    while (credits > 0) {
        cout << "\n--- New Round ---\n";
        cout << "Credits: " << credits << "\n";
        cout << "Place your bet: ";
        int bet;
        while (true) {
            cout << "Place your bet: ";
            cin >> bet;

            // Check if the input is valid
            if (cin.fail()) {
                cin.clear(); // Clear the error state
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard invalid input
                cout << "Invalid input. Please enter a valid number.\n";
                continue;
            }

            // Check if the bet is within valid range
            if (bet <= 0 || bet > credits) {
                cout << "Invalid bet amount. Please enter a number between 1 and " << credits << ".\n";
                continue;
            }

            break; // Exit the loop if the input is valid
        }
        vector<Card> deck = createDeck();
        shuffleDeck(deck);

        vector<Card> playerHand;
        vector<Card> dealerHand;

        // Initial deal
        playerHand.push_back(dealCard(deck));
        dealerHand.push_back(dealCard(deck));
        playerHand.push_back(dealCard(deck));
        dealerHand.push_back(dealCard(deck));

        bool splitAllowed = isPair(playerHand);
        

        bool roundOver = false;
        bool playerBusted = false;
        bool playerPassed = false;
        bool isSplit = false;
        vector<Card> splitHand;

        while (!roundOver) {
            cout << "\nDealer's hand: ";
            printHand(dealerHand, true);

            cout << "Your hand: ";
            printHand(playerHand);
            cout << "Total: " << calculateHandValue(playerHand) << endl;

            cout << "\nOptions:\n";
            cout << "(H)it\n(S)tand\n";
            if (splitAllowed) cout << "(P) Split\n";
            cout << "(D) Double Down\n";
            cout << "(X) Pass (forfeit half bet)\n";

            char choice;
            cin >> choice;
            choice = toupper(choice);

            if (choice == 'H') {
                playerHand.push_back(dealCard(deck));
                if (calculateHandValue(playerHand) > 21) {
                    cout << "You busted!\n";
                    playerBusted = true;
                    credits -= bet;
                    roundOver = true;
                }
            }
            else if (choice == 'S') {
                roundOver = true;
            }
            else if (choice == 'P' && splitAllowed) {
                isSplit = true;
                splitHand.push_back(playerHand[1]);
                playerHand.pop_back();
                playerHand.push_back(dealCard(deck));
                splitHand.push_back(dealCard(deck));
                cout << "Hand split into two hands.\n";
                roundOver = true;
            }
            else if (choice == 'D') {
				if (credits >= bet*2) {
					bet *= 2; // Double the bet
					cout << "You doubled down. New bet: " << bet << "\n";
					playerHand.push_back(dealCard(deck)); // Deal one more card
					if (calculateHandValue(playerHand) > 21) {
						cout << "You busted after doubling down!\n";
						playerBusted = true;
						credits -= bet; // Deduct the doubled bet
					}
				
					roundOver = true; // End the player's turn after doubling down
				}
				else {
					cout << "Not enough credits to double down.\n";
				}
            }
        
            else if (choice == 'X') {
                int penalty = bet / 2;
                cout << "You forfeited the round and lost " << penalty << " credits.\n";
                credits -= penalty;
                playerPassed = true;
                roundOver = true;
            }
            else {
                cout << "Invalid option.\n";
            }
        }

        if (!playerPassed && !playerBusted) {
            cout << "\n--- Dealer's Turn ---\n";
            printHand(dealerHand);
            dealerPlay(deck, dealerHand);
            int dealerTotal = calculateHandValue(dealerHand);
            cout << "Dealer's total: " << dealerTotal << "\n";

            auto resolveHand = [&](const vector<Card>& hand, string handName = "") {
                int playerTotal = calculateHandValue(hand);
                cout << (handName.empty() ? "" : handName + " ") << "Total: " << playerTotal << "\n";

                if (playerTotal > 21) {
                    cout << (handName.empty() ? "" : handName + " ") << "busted. You lose " << bet << " credits.\n";
                    credits -= bet;
                }
                else if (dealerTotal > 21 || playerTotal > dealerTotal) {
                    cout << "You win! You gain " << bet << " credits.\n";
                    credits += bet;
                }
                else if (playerTotal < dealerTotal) {
                    cout << "Dealer wins. You lose " << bet << " credits.\n";
                    credits -= bet;
                }
                else {
                    cout << "Push (tie). Bet returned.\n";
                }
                };

            resolveHand(playerHand, "Main Hand");
            if (isSplit) {
                cout << "\n--- Split Hand ---\n";
                printHand(splitHand);
                resolveHand(splitHand, "Split Hand");
            }
        }

        if (credits <= 0) {
            cout << "\nYou are out of credits. Game over!\n";
            break;
        }

        cout << "\nPlay another round? (Y/N): ";
        char cont;
        cin >> cont;
        if (toupper(cont) != 'Y') break;
    }
}

int main() {
    cout << "Welcome to Blackjack!\n";
    playBlackjack();
    cout << "Thanks for playing!\n";
    return 0;
}
