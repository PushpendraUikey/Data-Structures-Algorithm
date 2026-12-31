/*
 * File:    1357-ApplyDiscountEveryNele.cpp
 * Author:  Pushpendra Uikey
 * Problem: LeetCode 1357 - Apply Discount Every n Orders
 *
 *   A supermarket sells products with given ids and prices. Every n-th customer gets a
 *   discount percent off their bill. getBill(product, amount) returns the bill for the next
 *   customer, where amount[i] is how many units of product[i] they bought.
 *
 * Idea:
 *   Store id -> price in a hash map for O(1) lookups, and count customers. Customer number
 *   `customers` is discounted when customers % n == 0.
 *
 * Complexity: O(P) to build (P = number of products), O(k) per bill (k = items in the bill).
 */

#include <unordered_map>
#include <vector>

class Cashier {
    std::unordered_map<int, int> priceOf;   // product id -> price
    int every;                              // every `every`-th customer gets the discount
    int discountPct;                        // discount in percent, 0..100
    int customers = 0;                      // customers served so far

public:
    Cashier(int n, int discount, std::vector<int>& products, std::vector<int>& prices)
        : every(n), discountPct(discount) {
        for (int i = 0; i < (int)products.size(); i++) {
            priceOf[products[i]] = prices[i];
        }
    }

    double getBill(std::vector<int> product, std::vector<int> amount) {
        customers++;
        double bill = 0;
        for (int i = 0; i < (int)product.size(); i++) {
            bill += (double)priceOf.at(product[i]) * amount[i];   // .at(): never inserts a new key
        }
        if (customers % every == 0) {
            bill = bill * (100 - discountPct) / 100;
        }
        return bill;
    }
};
