//
//  2865.c
//  Test
//
//  Created by 梅少卿 on 2024/1/24.
//

#include <stdio.h>

#include "inc/2865.h"

static long long calculate(int* maxHeights, int maxHeightsSize, int maxPos) {
    int maxPosL = 0;
    int maxPosR = 0;

    // 往左削
    maxPosL = maxPos;
    for (int i=maxPos-1; i>=0; i--) {
        if(*(maxHeights+i) < *(maxHeights+maxPosL)) {
            maxPosL = i;
            continue;
        }
        
        if(*(maxHeights+i) > *(maxHeights+maxPosL)) {
            *(maxHeights+i) = *(maxHeights+maxPosL);
        }
    }

    // 往低位削
    maxPosR = maxPos;
    for (int i=maxPos+1; i<=maxHeightsSize-1; i++) {
        if(*(maxHeights+i) < *(maxHeights+maxPosR)) {
            maxPosR = i;
            continue;
        }
        
        if(*(maxHeights+i) > *(maxHeights+maxPosR)) {
            *(maxHeights+i) = *(maxHeights+maxPosR);
        }
    }

    // DEBUG OUTPUT:
    long long sum = 0;
    for (int i=0; i<maxHeightsSize; i++) {
        sum += *(maxHeights+i);
        printf("%d, ", *(maxHeights+i));
    }
    printf("\n");
    
    return sum;
}

static long long maximumSumOfHeights(int* maxHeights, int maxHeightsSize){

    long long maxValue = 0;

    int *tmp = (int *)malloc(maxHeightsSize*sizeof(int));
    for (int i=0; i<maxHeightsSize; i++) {
        memcpy(tmp, maxHeights, maxHeightsSize*sizeof(int));
        long long ret = calculate(tmp, maxHeightsSize, i);
        if (ret > maxValue) {
            maxValue = ret;
        }
    }
    free(tmp);

    printf("%lld\n", maxValue);
    return maxValue;
}

void func_2865(void) {
    int array[] = {5,3,4,1,1};
    
    maximumSumOfHeights(array, sizeof(array)/sizeof(int));
}
