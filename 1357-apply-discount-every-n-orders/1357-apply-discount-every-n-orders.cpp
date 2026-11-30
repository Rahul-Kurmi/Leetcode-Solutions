class Cashier {
public:
    int n ;
    int discount ;
    vector<int> products ;
    vector<int> prices ;
    int ithCustomer = 0 ;

    unordered_map<int, int> mp; // keep track of ith product price 


    Cashier(int n, int discount, vector<int>& products, vector<int>& prices) {
        this->n = n ;
        this->discount = discount ;
        this->products = products ;
        this->prices = prices ;


        for(int i = 0; i < products.size(); i++) {
            mp[products[i]] = prices[i];
        }
    }
    
    double getBill(vector<int> product, vector<int> amount) {
        ithCustomer++;
        double bill = 0 ;
        for(int i = 0 ; i < product.size() ; i++){
            bill += mp[product[i]] * amount[i];
        }

        if(ithCustomer % n == 0){
            return bill *((100.0 - discount) /  100.0);
        }
        else{
            return bill ;
        }
    }
};

/**
 * Your Cashier object will be instantiated and called as such:
 * Cashier* obj = new Cashier(n, discount, products, prices);
 * double param_1 = obj->getBill(product,amount);
 */