
#include <iostream>
#include <vector>
#include <algorithm>  // For min() function
using namespace std;

int main() {
    int n, amount;

    // Read the number of coin denominations
    cout << "Enter number of coin denominations: ";
    cin >> n;

    // Create a vector to store coin denominations
    vector<int> coins(n);

    // Read the coin values
    cout << "Enter coin denominations: ";
    for (int i = 0; i < n; i++) {
        cin >> coins[i];
    }

    // Read the target amount
    cout << "Enter total amount: ";
    cin >> amount;

    // Create DP array and initialize all values
    // with amount + 1 (a value representing infinity)
    vector<int> dp(amount + 1, amount + 1);

    // Zero coins are needed to make amount zero
    dp[0] = 0;

    // Calculate minimum coins for every amount
    for (int i = 1; i <= amount; i++) {

        // Check every available coin
        for (int coin : coins) {

            // Use the coin only if it is not greater than amount
            if (coin <= i) {

                // Update minimum number of coins
                dp[i] = min(dp[i], dp[i - coin] + 1);
            }
        }
    }

    // Display the minimum number of coins
    if (dp[amount] == amount + 1) {
        cout << "Amount cannot be formed using given coins." << endl;
    } else {
        cout << "Minimum coins = " << dp[amount] << endl;
    }

    return 0;
}
