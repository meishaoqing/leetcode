//
//  2765.c
//  Test
//
//  Created by 梅少卿 on 2024/1/23.
//

#include "inc/2765.h"

static int alternatingSubarray(int* nums, int numsSize){
    int count = 1;
    int newFlag = 0;
    int oldFlag = -2;
    int max = 0;

    // 遍历数组是基本操作
    for (int i=0; i<numsSize-1; i++) {
        
        newFlag = *(nums) - *(nums+1);
        
        // 前一个结果和后一个结果不一样
        if((oldFlag == -1 && newFlag == 1)
           || (oldFlag == 1 && newFlag == -1)
           || (newFlag == -1 && i == 0)) {  // 第一次匹配
            count++;

        } else {    // 打破了这一规则，需要保存当前结果，然后继续匹配
            if(count > max && count > 1) {
                max = count;
            }

            if(newFlag == -1) {
                count = 2;
            } else {
                count=1;
            }
        }
        
        oldFlag = newFlag;
        nums++;
    }
    
    count = max > count ? max : count;
    if(count>1) {
        return count;
    }
    return -1;
}

int func_2765(void) {
    int maxLen = 0;
    int nums[] = {4,5,6};
    
    maxLen = alternatingSubarray(nums, sizeof(nums)/sizeof(int));
    if (maxLen == -1) {
        printf("[2765] Don't have alternating sub-array\n");
        return -1;
    } else {
        printf("[2765] This is a alternation sub-array, max length is %d\n", maxLen);
        return 0;
    }
}
