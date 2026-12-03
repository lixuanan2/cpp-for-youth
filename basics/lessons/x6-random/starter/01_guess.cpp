#include <iostream>
using namespace std;

int main() {
    int secret = 0;
    cin >> secret;
    int guess = 0, tries = 0;
    while (guess != secret) {
        cin >> guess;
        tries++;
        if (guess > secret) {
            cout << "Too big" << endl;
        } else if (guess < secret) {
            cout << "Too small" << endl;
        }
    }
    cout << "Got it in " << tries << endl;
    return 0;
}
