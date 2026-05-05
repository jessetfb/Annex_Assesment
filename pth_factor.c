/*
 *
 * Strategy:
 *   Iterate i from 1 to sqrt(n).
 *   For every i that divides n, record i as a "small" factor.
 *   Each such i also gives a paired "large" factor n/i (unless i == n/i).
 */


#include <stdio.h>
#include <stdlib.h>
#include <math.h>


typedef long long ll;

   /*
     * The maximum number of small factors is bounded by sqrt(n).
    /* Collect all factors <= sqrt(n) */

ll pthFactor(ll n, ll p) {
    for (ll i = 1; i <= sq; i++) {
        if (n % i == 0) {
            small[sc++] = i;
        }
    }

    /*
     * Count large factors: those are n/small[i] for each small[i],
     * but only when n/small[i] != small[i] 
     */

    int lc = 0; 
    for (int i = 0; i < sc; i++) {
        if (small[i] != n / small[i]) {
            lc++;
        }
    }

    ll total = (ll)sc + (ll)lc;

    if (p > total) return 0;

    /*
     * If p <= sc, the answer is directly small[p-1].
     * Otherwise, we need the (p - sc)-th large factor.
     */

    if (p <= (ll)sc) {
        return small[p - 1];
    }

    /*
     * Walk large factors in ascending order.
    */

    ll rank = p - (ll)sc; 
    ll count = 0;
    for (int i = sc - 1; i >= 0; i--) {
        ll large = n / small[i];
        if (large != small[i]) { 
            count++;
            if (count == rank) return large;
        }
    }

    return 0; 
}

int main(void) {
    ll n, p;

    printf("Enter n and p: ");
    scanf("%lld %lld", &n, &p);

    printf("%lld\n", pthFactor(n, p));
    return 0;
}