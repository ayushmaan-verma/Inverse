#include<iostream>
#include<vector>
using namespace std;
using d = double;
int main(){
    //TAKING INPUT MATRIX.
    int m;
    cout << "ENTER ORDER OF MATRIX:\n";
    cin >> m;
    cout << endl << "ENTER THE MATRIX:" << endl;
    vector <vector<d>> matrix (m,vector<d>(m));
    cout << endl;
    for(int i=0;i<m;i++){
        for(int j=0;j<m;j++){
            cin >> matrix[i][j];
        }
    }

    //MAKING AN IDENTITY MATRIX OF SAME ORDER FOR PERFORMING ROW OPERATIONS SIMULTANEOUSLY.
    vector <vector<d>> inverse (m,vector<d>(m,0));
    for(int i=0;i<m;i++){
        inverse[i][i] = 1;
    }

    //GAUSS-JORDAN REDUCTION ALGORITHM.
    cout << endl;
    for(int k=0;k<m;k++){
        int z = k;
        while(!(matrix[z][k])){
            if(z + 1 == m){
                break;
            }
            z++;
        }
        for(int i=0;i<m;i++){
            swap(matrix[k][i],matrix[z][i]);
            swap(inverse[k][i],inverse[z][i]);
        }
        const d divisor = matrix[k][k];
        for(int i=0;i<m;i++){
            matrix[k][i] /= divisor;
            inverse[k][i] /= divisor;
        }
        for(int i=k+1;i<m;i++){
            const d multiplier = matrix[i][k];
            for(int j=0;j<m;j++){
                matrix[i][j] -= multiplier*matrix[k][j];
                inverse[i][j] -= multiplier*inverse[k][j];
            }
        }
    }
    for(int k=m-1;k>0;k--){
        for(int i=k-1;i>=0;i--){
            const d multiplier = matrix[i][k];
            for(int j=0;j<m;j++){
                matrix[i][j] -= multiplier*matrix[k][j];
                inverse[i][j] -= multiplier*inverse[k][j];
            }
        }
    }

    //CHECKING IF THE MATRIX IS SINGULAR, LATER PRINTING RESULT.
    bool isNonSingular = true;
    for(int i=0;i<m;i++){
        if(matrix[i][i] != 1){
            isNonSingular = false;
            break;
        }
    }
    cout << endl;
    if(isNonSingular){
        for(int i=0;i<m;i++){
            for(int j=0;j<m;j++){
                cout << inverse[i][j] << " ";
            }
            cout << endl;
        }
    }
    else{
        cout << "MATRIX IS SINGULAR. HENCE, IT'S INVERSE DOESN'T EXIST." << endl;
    }
}