#include "Recursion.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

/* Return the sum of the elements in array x[]
 * there are n elements in x[] (x[0].. x[n-1])
 * solve the problem recursively and
 * use an "n-1" type of decomposition
 *
 * NOTE: This function will NOT be graded and is merely provided for practice.
 */
int sumNums1(int x[], int n, int *calls) {
  *calls += 1;
  // TODO: Your code here
  if (n == 0){
    return 0;
  }
  return sumNums1(x, n-1, calls) + x[n - 1];
}

/*
 * Return the sum of the elements in array x[]
 * there are n elements in x[] (x[0].. x[n-1])
 * n may be either odd or even
 * solve the problem recursively and
 * use an "n/2" type of decomposition
 *
 * NOTE: This function will NOT be graded and is merely provided for practice.
 */
int sumNums2(int x[], int n, int *calls) {
  *calls += 1;
  // TODO: Your code here
  if (n == 1){
    return x[0];
  }
  return sumNums2(x, n/2, calls) + sumNums2(x + n/2, n - n/2, calls);
}

/*
 * Write a recursive function that revereses a positive n-digit integer x.
 * For example, if x = 12345, the function should return 54321.
 * Hint: use pow() from math.h
 */
int reverse(int x, int n, int *calls) {
  *calls += 1;
  // TODO: Your code here
  if (n == 1){
    return x;
  }
  int place = pow(10, n-1);
  return reverse(x % place, n - 1, calls) *10 + x/place;
}

/*
 * Given a linked list, remove all nodes that contain the character val
 * Don't forget to free memory for any nodes you remove
*/
Node* remove_nodes(Node* head, char val, int* calls) {
  *calls += 1;
  // TODO: Your code here
  if (head == NULL){
    return head;
  }
  head->next = remove_nodes(head->next, val, calls);

  if (head->data == val){
    Node* temp = head->next; 
    free(head);
    head = temp;
  }
  return head;

}

/* You are given a list of item weights that represent the weight of the ith
 * index item You are also given a maximum weight that your bag can hold.
 * Return the total weight of the subset of items that maximize the total weight
 * of the bag without going over the maximum weight
 */
int knapsack(int weights[], int n, int max_weight, int *calls) {
  *calls += 1;
  // TODO: Your code here
  if (n <= 0 || max_weight == 0){
    return 0;
  }
  if (max_weight - weights[n-1] < 0){
    int leaveIt = knapsack(weights, n-1, max_weight, calls); //leave it by default
    return leaveIt;
  }
  int useIt = weights[n-1] + knapsack(weights, n-1, max_weight - weights[n-1], calls);
  int leaveIt = knapsack(weights, n-1, max_weight, calls);
  if (useIt > leaveIt && useIt <= max_weight){
    return useIt;
  } else {
    return leaveIt;
  }
}

// Given a binary tree, return the weight of the least weight path (the path
// with the smallest sum of node values)
int least_weight_path(BinaryNode *root, int *calls) {
  *calls += 1;
  // TODO: Your code here
  if (root->left == NULL || root->right == NULL){
    return root->data;
  }
  int right = root->data + least_weight_path(root->right, calls);
  int left = root->data + least_weight_path(root->left, calls);
  if (right < left){
    return right;
  } else {
    return left;
  }
}

bool is_win(char board[3][3], char player) {
  // (Optional but recommended) TODO: Your code her
  int inRow = 0;
  for(int i = 0; i < 3; i++){
    if(board[i][i] == player){
      inRow++;
    }
  }
  if (inRow == 3){
    return true;
  }

  inRow = 0;
  for(int i = 0; i < 3; i++){
    if(board[i][2-i] == player){
      inRow++;
    }
  }
  if (inRow == 3){
    return true;
  }
  
  for(int i = 0; i < 3; i++){
    inRow = 0;
    for (int j = 0; j < 3; j++){
      if(board[i][j] == player){
        inRow++;
      }
    }
    if(inRow == 3){
      return true;
    }

    inRow = 0;
    for (int j = 0; j < 3; j++){
      if(board[j][i] == player){
        inRow++;
      }
    }
    if(inRow == 3){
      return true;
    }
  }
  return false;
}

/*
 * Given a tic-tac-toe board, return a Record struct that contains the number of
 * ways that X can win, the number of ways that O can win, and the number of
 * draws from the current board position.
 * The possible values of the board are 'X', 'O', and ' ' (space character for empty)
 */
Record tic_tac_toe(char board[3][3], bool is_x_turn, int *calls) {
  *calls += 1;
  Record x = {0};
  // TODO: Your code here
  if (is_win(board, 'X') && is_win(board, 'O')){
    printf("this is a stupid ass test case bro, they cant both winnnnn >:(");
    return x;
  }
  if (is_win(board, 'X')){
    x.x_wins++;
    return x;
  } else if (is_win(board, 'O')) {
    x.o_wins++;
    return x;
  }
  bool isFull = true;
  for (int i = 0; i < 3; i++){
    for (int j = 0; j < 3; j++){
      if(board[i][j] == ' '){
        isFull = false;
      }
    }
  }
  if (isFull){
    x.draws++;
    return x;
  }

  for (int i = 0; i < 3; i++){
    for (int j = 0; j < 3; j++){
      if(board[i][j] == ' '){ 
        if (is_x_turn){
          board[i][j] = 'X';
        } else {
          board[i][j] = 'O';
        }
        Record next = tic_tac_toe(board, !is_x_turn, calls);
        x.x_wins += next.x_wins;
        x.draws += next.draws;
        x.o_wins += next.o_wins;
        board[i][j] = ' ';
      }
    }
  }
  return x;
  
}
