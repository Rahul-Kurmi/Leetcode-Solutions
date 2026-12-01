class Solution {
public:
    typedef long long ll ;

    ll ab , bc , ac, abc ;

    ll calculateGCD(ll a , ll b){
        if(b == 0) return a ;
        return gcd(b , a % b );
    }

    ll calculateLCM(ll a ,  ll b){
        return (a / calculateGCD(a,b)) * b ;
    }
    

    ll countUglyNumbers(ll n,  ll a , ll b , ll c){
        ll count = n / a + n / b + n / c ;

        count -= n / ab ;
        count -= n / bc ;
        count -= n / ac ;

        count += n / abc;

        return count ;
    }

    ll nthUglyNumber(ll n, ll a, ll b, ll c) {
        ab = calculateLCM(a, b);
        bc = calculateLCM(b, c);
        ac = calculateLCM(a, c);
        abc = calculateLCM(ab, c);

        ll left = 1 ;
        ll right = 2e9 ; // given result will be in range [1, 2 * 1e9]

        ll result = 2e9;

        while(left <= right){
            ll mid = left + (right - left) / 2 ;

            if(countUglyNumbers(mid, a, b, c) >= n){
                result = mid ;
                right = mid - 1;
            }
            else{
                left = mid + 1; 
            }
        }

        return result ;
    }
};