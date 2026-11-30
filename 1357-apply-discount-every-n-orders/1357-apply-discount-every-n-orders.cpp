class Cashier {
    int n, disc, cnt = 0;
    int p[201];

public:
    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n;
        this->disc = discount;
        for (int i = 0; i < products.size(); ++i) {
            p[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        double res = 0;
        for (int i = 0; i < product.size(); ++i) {
            res += p[product[i]] * amount[i];
        }
        if (++cnt % n == 0) {
            res *= (100.0 - disc) / 100.0;
        }
        return res;
    }
};