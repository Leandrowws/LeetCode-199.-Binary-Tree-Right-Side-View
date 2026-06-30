#include <stdio.h>
#include <stdlib.h>

struct TreeNode {
    int val;
    struct TreeNode* left;
    struct TreeNode* right;
};

struct TreeNode* Inserir(struct TreeNode* root, int val) {
    if(root==NULL) {
        struct TreeNode* aux = (struct TreeNode*)malloc(sizeof(struct TreeNode));
        aux->val = val;
        aux->left = NULL;
        aux->right = NULL;
        return aux;
    } else {
        if(val < root->val) {
            root->left = Inserir(root->left, val);
        } else {
            root->right = Inserir(root->right, val);
        }
        return root;
    }
}

int Altura(struct TreeNode* root) {
    if(root==NULL) {
        return -1;
    } else {
        int esq = Altura(root->left);
        int dir = Altura(root->right);
        if(esq > dir) {
            return esq + 1;
        } else {
            return dir + 1;
        }
    }
}

void vetorLado(struct TreeNode* root, int* vet, int nivel) {
    if(root!=NULL) {
    vet[nivel] = root->val;
    vetorLado(root->left, vet, nivel + 1);
    vetorLado(root->right, vet, nivel + 1);
    }
}

int* rightSideView(struct TreeNode* root, int* returnSize) {
    if(root==NULL) {
        *returnSize = 0;
        return NULL;
    }

    *returnSize = Altura(root) + 1;
    
    int* vet = (int*)malloc(sizeof(int) * *returnSize);
    vetorLado(root, vet, 0);
    return vet;
}

void Imprimir(struct TreeNode* root) {
    if(root!=NULL) {
        Imprimir(root->left);
        printf("%d ", root->val);
        Imprimir(root->right);
    }
}

int main() {
    struct TreeNode* arv = NULL;
    int returnSize;

    arv = Inserir(arv, 10);
    arv = Inserir(arv, 9);
    arv = Inserir(arv, 8);
    arv = Inserir(arv, 17);
    arv = Inserir(arv, 0);

    printf("Arvore: ");
    Imprimir(arv);

    int* vet = rightSideView(arv, &returnSize);

    printf("\nVista de lado da arvore: ");
    for(int i = 0; i < returnSize; i++) {
        printf("%d ", vet[i]);
    }
   
    return 0;
}
