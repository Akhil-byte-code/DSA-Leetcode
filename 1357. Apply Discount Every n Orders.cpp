class Cashier {
    int n, discount, count;
    int price[201];   // product ID (1..200) -> price

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->discount = discount;
        this->count = 0;
        for (int i = 0; i < (int)products.size(); i++) {
            price[products[i]] = prices[i];
        }
    }

    double getBill(vector<int> product, vector<int> amount) {
        count++;
        long long bill = 0;
        for (int j = 0; j < (int)product.size(); j++) {
            bill += (long long)amount[j] * price[product[j]];
        }
        if (count % n == 0) {
            return bill * (100 - discount) / 100.0;
        }
        return (double)bill;
    }
};
