// :)
#include<bits/stdc++.h>
using namespace std;

struct Implicant
{
    vector<int> element;
    vector<int> value;
    bool mark;
};

bool check_input_validity(vector<int> vec, int variable) {
    int range = pow(2, variable);
    for (size_t i = 0; i < vec.size(); i++)
    {
        if(vec[i] >= range) {
            return false;
        }
    }
    return true;
}

void input_minterm(vector<int> &arr) {
    cout << "Enter minterm values (1 2 3 ...) (enter -1 after all the inputs): " << endl;
    while (1)
    {
        int user_input;
        cin >> user_input;
        if(user_input == -1) {
            break;
        } else {
            arr.push_back(user_input);
        }
    }
}

void remove_duplicate(vector<int> &vec) {
    for (size_t i = 0; i < vec.size(); ++i) {
        for (size_t j = i + 1; j < vec.size(); ) {
            if (vec[i] == vec[j]) {
                vec.erase(vec.begin() + j);
            } else {
                ++j;
            }
        }
    }
}

vector<vector<int>> binary_converter(vector<int> &vec, int variable) {
    vector<vector<int>> binary_value(vec.size(), vector<int>(variable, 0));
    for(size_t i = 0; i < vec.size(); i++) { 

        int number = vec[i];
        int index = variable-1;

        while (number != 0 && index >= 0)
        {
            binary_value[i][index] = number%2;
            number = number/2;
            index--;
        }
    }

    return binary_value;
    
}

Implicant createImplicant(vector<int> &member, vector<int> &data){
    Implicant newImplicant;
    newImplicant.element = member;
    newImplicant.value = data;
    newImplicant.mark = false;

    return newImplicant;
}

vector<vector<Implicant>> group(vector<int> &min, vector<vector<int>> &vec, int variable) {
    vector<vector<Implicant>> grp(variable+1);

    for (size_t i = 0; i < vec.size(); i++)
    {
        int counter = 0;
        for (size_t j = 0; j < vec[i].size(); j++)
        {
            if(vec[i][j] == 1) {
                counter++;
            }
        }
        vector<int> single_value = {min[i]};
        grp[counter].push_back(createImplicant(single_value, vec[i]));
    }
    return grp;
}

void printImplicant(Implicant imp) {
    for (size_t i = 0; i < imp.element.size(); i++)
    {
        cout << imp.element[i] << ", ";
    }
    cout << ": ";
    for (size_t j = 0; j < imp.value.size(); j++)
    {
        cout << imp.value[j] << " ";
    }
    cout << endl;
}

void _print(vector<vector<Implicant>> node) {
    for (size_t i = 0; i < node.size(); i++)
    {
        cout << "Group " << i << endl;
        for (size_t j = 0; j < node[i].size(); j++)
        {
            printImplicant(node[i][j]);
        }
    }
}

bool can_create_group(vector<int> var1, vector<int> var2) {
    int  counter = 0;
    for (size_t i = 0; i < var1.size(); i++)
    {
        if(var1[i] != var2[i]) {
            counter++;
        }
    }
    if(counter == 1) {
        return true;
    } else {
        return false;
    }
}

Implicant combineImplicant(Implicant imp1, Implicant imp2) {
    Implicant result;
    result.value.resize(imp1.value.size());
    result.element = imp1.element;
    for (size_t i = 0; i < imp2.element.size(); i++)
    {
        result.element.push_back(imp2.element[i]);
    }
    
    for (size_t i = 0; i < imp1.value.size(); i++)
    {
        if(imp1.value[i] == imp2.value[i]) {
            result.value[i] = imp1.value[i];
        } else {
            result.value[i] = -1;
        }
    }
    
    return result;

}

bool is_duplicate(Implicant imp, vector<Implicant> group) {
    for (size_t i = 0; i < group.size(); i++)
    {
        bool value_match = true;
        for (size_t j = 0; j < imp.value.size(); ++j) {
            if (imp.value[j] != group[i].value[j]) {
                value_match = false;
                break;
            }
        }
        if(value_match) {
            vector<int> a = imp.element;
            vector<int> b = group[i].element;
            sort(a.begin(), a.end());
            sort(b.begin(), b.end());
            if(a == b) { return true; }
        }
    }
    return false;
}

vector<vector<Implicant>> create_column(vector<vector<Implicant>> &group) {
    vector<vector<Implicant>> next_column(group.size() - 1);
    for (size_t i = 0; i < group.size() - 1; i++)
    {
        if(group[i].empty() || group[i+1].empty()) {
            continue;            
        }
        for (size_t j = 0; j < group[i].size(); j++)
        {
            for (size_t k = 0; k < group[i+1].size(); k++)
            {
                Implicant imp1 = group[i][j];
                Implicant imp2 = group[i+1][k];
                
                if(can_create_group(imp1.value, imp2.value)) {
                    group[i][j].mark = true;
                    group[i+1][k].mark = true;
                    Implicant combined = combineImplicant(imp1, imp2);
                    if(!is_duplicate(combined, next_column[i])) {
                        next_column[i].push_back(combined);
                    }
                }
            }
            
        }
        
    }
    return next_column;
}

vector<Implicant> find_prime_implicant(vector<vector<Implicant>> current_column) {
    vector<vector<Implicant>> next_column;
    vector<Implicant> prime_implicant;

    while (true)
    {
        next_column = create_column(current_column);

        for (size_t i = 0; i < current_column.size(); i++)
        {
            for (size_t j = 0; j < current_column[i].size(); j++)
            {
                Implicant imp = current_column[i][j];
                if(!imp.mark && !is_duplicate(imp, prime_implicant)) {
                    prime_implicant.push_back(imp);
                }
            }
        }

        bool nothing_new = false;

        for (size_t i = 0; i < next_column.size(); i++)
        {
            if(!next_column[i].empty()) {
                nothing_new = true;
                break;
            }
        }
        
        if(!nothing_new) { break; }

        current_column = next_column;
    }
    return prime_implicant;
}

void row_col_clearence(int size, int number, vector<vector<int>> &vec) {

    for (int i = 0; i < size; i++)
    {
        if(vec[number][i] == 1) {
            vec[number][i] = 3;
        } else {
            vec[number][i] = 2;
        }
    }
}

void print_expression(vector<Implicant> vec) {
    for (size_t i = 0; i < vec.size(); i++)
    {
        for (size_t j = 0; j < vec[i].value.size(); j++)
        {
            if(vec[i].value[j] != -1) {
                switch (j)
                {
                    case 0: 
                    cout << 'A';
                    break;

                    case 1: 
                    cout << 'B';
                    break;

                    case 2: 
                    cout << 'C';
                    break;

                    case 3: 
                    cout << 'D';
                    break;
                
                    case 4: 
                    cout << 'E';
                    break;

                    case 5: 
                    cout << 'F';
                    break;

                default:
                    break;
                }
                if(vec[i].value[j] == 0) {
                    cout << "'";
                }
            }
        }
        if(i < vec.size() - 1 ) {
            cout << " + ";
        }
    }
    
}

bool isSubset(vector<int> small, vector<int> large) {
    sort(small.begin(), small.end());
    sort(large.begin(), large.end());
    return includes(large.begin(), large.end(), small.begin(), small.end());
}

void selection_of_prime_implicants(vector<Implicant> primeImp, vector<int> minterm_value) {
    vector<Implicant> selected_prime_implicants;
    int row = minterm_value.size();
    int col = primeImp.size();
    vector<vector<int>> table(col, vector<int> (row, 0));
    for (size_t i = 0; i < primeImp.size(); i++)
    {
        for (size_t j = 0; j < primeImp[i].element.size(); j++)
        {
            int cross = primeImp[i].element[j];
            int index = -1;
            for (size_t k = 0; k < minterm_value.size(); k++)
            {
                if(minterm_value[k] == cross) {
                    index = k;
                    break;
                }
            }
            if(index != -1) {
                table[i][index] = 1;
            }
        }
    }

    vector<vector<int>> dummy = table;
    for (int i = 0; i < row; i++)
    {
        int counter = 0;
        int col_number = -1;
        for (int j = 0; j < col; j++)
        {
            if(table[j][i] == 1) {
                col_number = j;
                counter++;
            } else {
                continue;
            }
        }
        if(counter == 1) {
            if(!is_duplicate(primeImp[col_number], selected_prime_implicants)){
                selected_prime_implicants.push_back(primeImp[col_number]);
                row_col_clearence(row, col_number, dummy);
            }
        }
    }

    table = dummy;

    vector<int> extra = {};

    for (int i = 0; i < row; i++)
    {
        bool acceptable = true;
        for (int j = 0; j < col; j++)
        {
            if(table[j][i] == 3) {
                acceptable = false;
                break;
            }
        }
        if(acceptable) {
            extra.push_back(minterm_value[i]);
        }
    }
       

    if(!extra.empty()) {
        bool flag = false;
        for (size_t i = 0; i < primeImp.size(); i++)
        {
            if(primeImp[i].element == extra && !is_duplicate(primeImp[i], selected_prime_implicants)) {
                selected_prime_implicants.push_back(primeImp[i]);
                flag = true;
            }
        }
        if(!flag) {
            for (size_t i = 0; i < primeImp.size(); i++)
            {
                if(isSubset(extra, primeImp[i].element)) {
                    selected_prime_implicants.push_back(primeImp[i]);
                    break;
                }
            }
        }
    }    
    
    print_expression(selected_prime_implicants);    

}


int main()
{
    int variable;
    vector<int> minterm_value;

    cout << "A program for converting minterms to expression: " << endl;
    cout << "Enter total bit (2, 3, 4): ";

    cin >> variable;
    input_minterm(minterm_value);

    if(check_input_validity(minterm_value, variable)) {
        remove_duplicate(minterm_value);
        
        vector<vector<int>> binary_value;
        vector<vector<Implicant>> current_column;
        vector<Implicant> prime_implicants;

        binary_value = binary_converter(minterm_value, variable);

        current_column = group(minterm_value, binary_value, variable);

        prime_implicants = find_prime_implicant(current_column);
    
        selection_of_prime_implicants(prime_implicants, minterm_value);
    } else {
        cout << "Invalid input!";
    }
    return 0;
}