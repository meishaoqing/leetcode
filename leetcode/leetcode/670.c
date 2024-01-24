//
//  main.c
//  Test
//
//  Created by 梅少卿 on 2024/1/20.
//

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#include "inc/670.h"

// ret >= 0 : 返回array中最大值所在坐标
// ret < 0 : 完成交换或出错
static int doSwap(char *array, int size) {
    int maxPos = 0;
    
    // 非法参数
    if(array == NULL || size <=0) return -1;

    // 只有一个元素
    if(size == 1) return 0;
    
    // 从最高位开始找，找到数组中的最大值的最右位置
    for(int i=1; i<=size; i++) {
        if(array[size-i] >= array[maxPos]) {
            maxPos = size-i;
        }
    }

    if(array[maxPos] != array[size-1]) {  // 最大值不是最高位，就把他和最高位交换
        int tmp;
        tmp = array[maxPos];
        array[maxPos] = array[size-1];
        array[size-1] = tmp;

        return 0;
    } else {    // 最大值是最高位，就继续找子集
        return doSwap(array, size-1);  // size-2是因为size-1是最高位，需要次高位进行递归
    }
}

static int maximumSwap(int num) {
    /*
     * 从左到右，次高位大于高位的那个数可以往前交换
     */
    const char MAX_LEN = 8; // 题干说明最长8位数
    char array[MAX_LEN];
    int reminder;
    int result = 0;
    int len = 0;
    memset(&array, 0, MAX_LEN);
    
    if (num == 0) return num;
    
    // 将数字拆为为数组 1234 => [1,2,3,4]
    for(int i=0; i<MAX_LEN; i++) {
        reminder = num % 10;
        num /= 10;
        array[i] = reminder;

        len++;
        
        if(num == 0) break;
    }
    
    doSwap(array, len);

    // 将数组恢复成数字
    for(int i=len-1; i>=0; i--) {
        result = (result*10) + array[i];
    }

    return result;
}

int func_670(void) {
    int value[] = {99098, 98368, 2736, 9973, 54931, 11119, 8080801, 180801, 1993};
    int result[] = {99908, 98863, 7236, 9973, 94531, 91111, 8880001, 880101, 9913};
    for (int i=0; i<(sizeof(value)/sizeof(int)); i++) {
        int ret = maximumSwap(value[i]);
        if(ret != result[i]) {
            printf("[670] Something likes wrong: %d - %d\n", value[i], ret);
            return -1;
        }
    }
    printf("[670] Success\n");
    return 0;
}
