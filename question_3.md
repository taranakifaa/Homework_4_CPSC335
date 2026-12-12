# Question 3 Instructions
Given an array A of size N-1 that contains all integers in the range of 1 to N, except one missing integer, design a pseudocode for an efficient algorithm (the time complexity must be O(N)) to find the missing number. There are no duplicates in the list. You may not create another array to solve this problem.

# Pseudocode/Code
```
array_a = [3,5,6,2,1,4,10,9,8]
# a mixed array of size 9 from 1 to N where N is 10 (aka the array has numbers 1-10)
# 7 is missing so let's find it!

list.sort(array_a) # a python command that sorts the array in place !

# the problem is essentially an arithmetic series with a missing number
# we can use formula for partial sums of an arithmetic series which is: sum = (n/2)*(a1+an)
# since the array is sorted now we can access the numbers needed to 
# calculate the expected final sum!

expected_sum = (array_a[-1]/2)*(array_a[0]+array_a[-1])
# in this case, array_a[-1] should be equal to 10 (which is our amount
# of numbers in the series)
# array[0] is our first number in the series (which is our a1) and 
# array[-1] accesses the last element (our an) which is also 10

print(f"The expected sum is {expected_sum}\n") #prints out expected_sum to terminal

actual_sum = 0 #initializes the actual_sum variable before the for loop below!

for num in array_a:
    #adds every number in the array to find the actual sum of all the numbers we have
    actual_sum += num

print(f"The actual sum is {actual_sum}") #prints out actual_sum to terminal

#now we subtract our actual sum from the expected sum to find the number that's missing
missing_num = expected_sum - actual_sum

print(f"The missing number is {missing_num}") #print the missing number to the terminal!
```
