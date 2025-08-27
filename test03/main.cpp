#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// ==========================
// PotionRecipe 클래스
// ==========================
class PotionRecipe 
{
public:
    string potionName;
    vector<string> ingredients;

    PotionRecipe(const string& name, const vector<string>& ingredients)
        : potionName(name), ingredients(ingredients) 
    {
    }
};

// ==========================
// AlchemyWorkshop 클래스
// ==========================
class AlchemyWorkshop 
{
private:
    vector<PotionRecipe> recipes;

public:
    // 레시피 추가
    void addRecipe(const string& name, const vector<string>& ingredients) 
    {
        recipes.emplace_back(name, ingredients);
        cout << ">> 새로운 레시피 '" << name << "'이(가) 추가되었습니다." << endl;
    }

    // 전체 레시피 출력
    void displayAllRecipes() const 
    {
        if (recipes.empty()) 
        {
            cout << "아직 등록된 레시피가 없습니다." << endl;
            return;
        }

        cout << "\n--- [ 전체 레시피 목록 ] ---" << endl;
        for (const auto& recipe : recipes) {
            cout << "- 물약 이름: " << recipe.potionName << endl;
            cout << "  > 필요 재료: ";
            for (size_t j = 0; j < recipe.ingredients.size(); ++j) {
                cout << recipe.ingredients[j];
                if (j < recipe.ingredients.size() - 1) cout << ", ";
            }
            cout << endl;
        }
        cout << "---------------------------\n";
    }

    // 물약 이름으로 검색
    PotionRecipe* searchRecipeByName(const string& name) 
    {
        for (auto& recipe : recipes) 
        {
            if (recipe.potionName == name) 
            {
                return &recipe;
            }
        }
        return nullptr;
    }

    // 특정 재료로 검색
    vector<PotionRecipe> searchRecipeByIngredient(const string& ingredient) const 
    {
        vector<PotionRecipe> results;
        for (const auto& recipe : recipes) 
        {
            if (find(recipe.ingredients.begin(), recipe.ingredients.end(), ingredient) != recipe.ingredients.end()) 
            {
                results.push_back(recipe);
            }
        }
        return results;
    }
};

// ==========================
// main 함수
// ==========================
int main() 
{
    AlchemyWorkshop myWorkshop;

    while (true) 
    {
        cout << "\n연금술 공방 관리 시스템" << endl;
        cout << "1. 레시피 추가" << endl;
        cout << "2. 모든 레시피 출력" << endl;
        cout << "3. 이름으로 레시피 검색" << endl;
        cout << "4. 재료로 레시피 검색" << endl;
        cout << "5. 종료" << endl;
        cout << "선택: ";

        int choice;
        cin >> choice;

        if (cin.fail()) 
        {
            cout << "잘못된 입력입니다. 숫자를 입력해주세요." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        cin.ignore(10000, '\n'); // 엔터 제거

        if (choice == 1) 
        {
            string name;
            cout << "물약 이름: ";
            getline(cin, name);

            vector<string> ingredients_input;
            string ingredient;
            cout << "필요한 재료들을 입력하세요. (입력 완료 시 '끝' 입력)" << endl;
            while (true) 
            {
                cout << "재료 입력: ";
                getline(cin, ingredient);
                if (ingredient == "끝") break;
                if (!ingredient.empty()) ingredients_input.push_back(ingredient);
            }

            if (!ingredients_input.empty()) 
            {
                myWorkshop.addRecipe(name, ingredients_input);
            }
            else 
            {
                cout << ">> 재료가 입력되지 않아 레시피 추가를 취소합니다." << endl;
            }

        }
        else if (choice == 2) 
        {
            myWorkshop.displayAllRecipes();

        }
        else if (choice == 3) 
        {
            string name;
            cout << "검색할 물약 이름: ";
            getline(cin, name);

            PotionRecipe* found = myWorkshop.searchRecipeByName(name);
            if (found) 
            {
                cout << ">> 검색 결과: " << found->potionName << endl;
                cout << "   재료: ";
                for (size_t j = 0; j < found->ingredients.size(); ++j) 
                {
                    cout << found->ingredients[j];
                    if (j < found->ingredients.size() - 1) cout << ", ";
                }
                cout << endl;
            }
            else 
            {
                cout << ">> '" << name << "' 레시피를 찾을 수 없습니다." << endl;
            }

        }
        else if (choice == 4) 
        {
            string ingredient;
            cout << "검색할 재료 이름: ";
            getline(cin, ingredient);

            vector<PotionRecipe> results = myWorkshop.searchRecipeByIngredient(ingredient);
            if (results.empty()) 
            {
                cout << ">> '" << ingredient << "' 재료를 포함하는 레시피가 없습니다." << endl;
            }
            else 
            {
                cout << "\n--- '" << ingredient << "' 재료가 포함된 레시피 ---" << endl;
                for (const auto& r : results) 
                {
                    cout << "- " << r.potionName << endl;
                }
                cout << "---------------------------------" << endl;
            }

        }
        else if (choice == 5) 
        {
            cout << "공방 문을 닫습니다..." << endl;
            break;

        }
        else 
        {
            cout << "잘못된 선택입니다. 다시 시도하세요." << endl;
        }
    }

    return 0;
}
