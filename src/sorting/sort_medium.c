/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_medium.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atatbat <atatbat@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 14:23:41 by atatbat           #+#    #+#             */
/*   Updated: 2026/11/30 21:37:44 by atatbat          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

static int *merge(int *sorted_arr1, int low, int mid, int high)
{
    int i = low;
    int j = mid + 1;
    int k = 0;
    int *arr = malloc((high - low + 1) * sizeof(int));
    if (!arr)
        return (NULL);
    int x = 0;
    while (x < high)
    {
        printf("%d ||", sorted_arr1[x]);
        x++;
    }
    while (i <= mid && j <= high)
    {
        if (sorted_arr1[i] < sorted_arr1[j])
        {
            arr[k] = sorted_arr1[i];
            k++;
            i++;
        }else{
            arr[k] = sorted_arr1[j];
            k++;
            j++;
        }
    }
    printf("\ni: %d, j: %d, k: %d\n", i, j, k);
    while (i <= mid)
    {
        arr[k] = sorted_arr1[i];
        k++;
        i++;
    }
    while(j <= high)
    {
        arr[k] = sorted_arr1[j];
        k++;
        j++;
    }
    int z = 0;
    while (z <= high - low)
    {
        sorted_arr1[low + z] = arr[z];
        z++;
    }
    free(arr);
    return (sorted_arr1);
}

int *merge_sort(int *arr, int low, int high)
{
    int mid;
    
    mid = 0;
    if (low < high)
    {
        mid = (low + high) / 2;
        merge_sort(arr, low, mid);
        merge_sort(arr, mid + 1, high);
        return (merge(arr, low, mid, high));
    }
    return (arr);
}

int main(void)
{
    int arr[] = {9, -1, 3, 1, 7, 4, 5, 2};
    int size = 8;
    int *s_arr = merge_sort(arr, 0, size - 1);
    int i = 0;
    printf("sorted array\n");
    while (i < size)
    {
        printf("%d ||" , s_arr[i]);
        i++;
    }
    return (0);
}