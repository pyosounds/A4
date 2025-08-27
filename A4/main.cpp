#include <iostream>
#include <vector>
#include <string>
#include <map>

// PotionRecipe 클래스: 재료 목록을 vector<string>으로 변경
class PotionRecipe
{
public:
    std::string potionName;
    std::vector<std::string> ingredients; // 단일 재료에서 재료 '목록'으로 변경

    // 생성자: 재료 목록을 받아 초기화하도록 수정
    PotionRecipe(const std::string& name, const std::vector<std::string>& ingredients)
        : potionName(name)
        , ingredients(ingredients)
    {
    }
};

// RecipeManager: 레시피 관리
class RecipeManager
{
private:
    std::vector<PotionRecipe> recipes;

public:
    PotionRecipe* addRecipe(const std::string& name, std::vector<std::string> ingredients)
    {
        recipes.push_back(PotionRecipe(name, ingredients));
        std::cout << ">> 새로운 레시피 '" << name << "'이(가) 추가되었습니다." << std::endl;

        return &recipes[recipes.size() - 1];
    }

    const PotionRecipe* findRecipeByName(const std::string& name) const
    {
        for (size_t i = 0; i < recipes.size(); ++i)
        {
            if (recipes[i].potionName == name)
            {
                return &recipes[i];
            }
        }

        return nullptr;
    }

    std::vector<PotionRecipe> findRecipesByIngredient(const std::string& ingredient) const
    {
        std::vector<PotionRecipe> returnVector;

        for (size_t i = 0; i < recipes.size(); ++i)
        {
            for (size_t j = 0; j < recipes[i].ingredients.size(); ++j)
            {
                if (recipes[i].ingredients[j] == ingredient)
                {
                    returnVector.push_back(recipes[i]);
                }
            }
        }

        return returnVector;
    }

    const std::vector<PotionRecipe>& getAllRecipes() const
    {
        if (recipes.empty())
        {
            std::cout << "아직 등록된 레시피가 없습니다." << std::endl;
            return recipes;
        }

        std::cout << "\n--- [ 전체 레시피 목록 ] ---" << std::endl;
        for (size_t i = 0; i < recipes.size(); ++i)
        {
            std::cout << "- 물약 이름: " << recipes[i].potionName << std::endl;
            std::cout << "  > 필요 재료: ";

            // 재료 목록을 순회하며 출력
            for (size_t j = 0; j < recipes[i].ingredients.size(); ++j)
            {
                std::cout << recipes[i].ingredients[j];

                // 마지막 재료가 아니면 쉼표로 구분
                if (j < recipes[i].ingredients.size() - 1)
                {
                    std::cout << ", ";
                }
            }
            std::cout << std::endl;
        }
        std::cout << "---------------------------\n";

        return recipes;
    }
};

// StockManager: 재고 관리
class StockManager
{
private:
    std::map<std::string, int> potionStock;
    const int MAX_STOCK = 3;

public:
    void initializeStock(const std::string& potionName)
    {
        potionStock[potionName] = MAX_STOCK;
    }

    bool dispensePotion(const std::string& potionName)
    {
        auto findIter = potionStock.find(potionName);
    
        // 목록에 없거나 재고가 1개 미만인 경우 지급 X
        if (findIter == potionStock.end() || findIter->second < 1)
        {
            std::cout << "물약을 지급할 수 없습니다.\n" << std::endl;
            return false;
        }
        // 재고가 1개 이상인 경우 지급
        else
        {            
            findIter->second -= 1;
            std::cout << "물약이 지급되었습니다." << std::endl;
            std::cout << "재고: " << findIter->second << std::endl << std::endl;            
            return true;
        }        
    }

    void returnPotion(const std::string& potionName)
    {
        auto findIter = potionStock.find(potionName);

        // 목록에 없을 경우
        if (findIter == potionStock.end())
        {
            std::cout << "목록에 없는 물약입니다.\n" << std::endl;
            return;
        }

        // 재고가 3 이상일 때 반납할 경우
        if (findIter->second >= MAX_STOCK)
        {
            std::cout << "더 이상 반납할 수 없습니다.\n" << std::endl;
            return;
        }
                
        findIter->second += 1;
        std::cout << "공병이 회수되었습니다." << std::endl;
        std::cout << "재고: " << findIter->second << std::endl << std::endl;
    }

    int getStock(const std::string& potionName)
    {
        auto findIter = potionStock.find(potionName);

        // 목록에 없을 경우
        if (findIter == potionStock.end())
        {
            std::cout << "목록에 없는 물약입니다.\n" << std::endl;
            return -1;
        }        

        std::cout << potionName << "의 재고는 " << findIter->second << " 입니다.\n" << std::endl;
        return findIter->second;
    }
};

// AlchemyWorkshop 클래스: 레시피 목록을 관리
class AlchemyWorkshop
{
private:
    RecipeManager rMgr;
    StockManager sMgr;

public:
    // addRecipe 메서드
    void addRecipe(const std::string& name, const std::vector<std::string>& ingredients)
    {
        rMgr.addRecipe(name, ingredients);
        sMgr.initializeStock(name);
    }

    // 모든 레시피 출력 메서드
    void displayAllRecipes() const
    {
        rMgr.getAllRecipes();
    }

    // 레시피 이름으로 찾기
    PotionRecipe searchRecipeByName(const std::string& name) const
    {
        const PotionRecipe* pRecipe = rMgr.findRecipeByName(name);

        if (pRecipe == nullptr)
        {
            std::vector<std::string> ingred;
            return PotionRecipe("NONE", ingred);
        }        

        return *pRecipe;
    }

    // 재료로 레시피 찾기
    std::vector<PotionRecipe> searchRecipeByIngredient(const std::string& ingredient) const
    {
        return rMgr.findRecipesByIngredient(ingredient);
    }

    // 재고 초기화
    void initializePotionStock(const std::string& potionName)
    {
        sMgr.initializeStock(potionName);
    }

    // 물약 1개 지급
    bool dispensePotion(const std::string& potionName)
    {
        return sMgr.dispensePotion(potionName);
    }

    // 물약 1개 회수
    void returnPotion(const std::string& potionName)
    {
        sMgr.returnPotion(potionName);
    }

    // 물약 재고 확인
    int getStock(const std::string& potionName)
    {
        return sMgr.getStock(potionName);
    }
};

int main()
{
    AlchemyWorkshop myWorkshop;

    while (true)
    {
        std::cout << "⚗️ 연금술 공방 관리 시스템" << std::endl;
        std::cout << "1. 레시피 추가" << std::endl;
        std::cout << "2. 모든 레시피 출력" << std::endl;
        std::cout << "3. 이름으로 레시피 찾기" << std::endl;
        std::cout << "4. 재료로 레시피 찾기" << std::endl;
        std::cout << "5. 물약 지급" << std::endl;
        std::cout << "6. 물약 회수" << std::endl;
        std::cout << "7. 물약 재고 확인" << std::endl;
        std::cout << "8. 종료" << std::endl;
        std::cout << "선택: ";

        int choice;
        std::cin >> choice;

        if (std::cin.fail())
        {
            std::cout << "잘못된 입력입니다. 숫자를 입력해주세요." << std::endl;
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 1)
        {
            std::string name;
            std::cout << "물약 이름: ";
            std::cin.ignore(10000, '\n');
            std::getline(std::cin, name);

            // 여러 재료를 입력받기 위한 로직
            std::vector<std::string> ingredients_input;
            std::string ingredient;
            std::cout << "필요한 재료들을 입력하세요. (입력 완료 시 '끝' 입력)" << std::endl;

            while (true)
            {
                std::cout << "재료 입력: ";
                std::getline(std::cin, ingredient);

                // 사용자가 '끝'을 입력하면 재료 입력 종료
                if (ingredient == "끝")
                {
                    break;
                }
                ingredients_input.push_back(ingredient);
            }

            // 입력받은 재료가 하나 이상 있을 때만 레시피 추가
            if (!ingredients_input.empty())
            {
                myWorkshop.addRecipe(name, ingredients_input);                
            }
            else
            {
                std::cout << ">> 재료가 입력되지 않아 레시피 추가를 취소합니다." << std::endl;
            }
        }
        else if (choice == 2)
        {
            myWorkshop.displayAllRecipes();

        }
        else if (choice == 3)
        {
            std::string name;
            std::cout << "물약 이름: ";
            std::cin.ignore(10000, '\n');
            std::getline(std::cin, name);

            PotionRecipe recipe = myWorkshop.searchRecipeByName(name);

            // 레시피 찾지 못함
            if (recipe.potionName == "NONE")
            {
                std::cout << "레시피를 찾지 못했습니다." << std::endl;
            }
            // 레시피 찾음
            else
            {
                std::cout << "- 물약 이름: " << recipe.potionName << std::endl;
                std::cout << "  > 필요 재료: ";

                // 재료 목록을 순회하며 출력
                for (size_t j = 0; j < recipe.ingredients.size(); ++j)
                {
                    std::cout << recipe.ingredients[j];

                    // 마지막 재료가 아니면 쉼표로 구분
                    if (j < recipe.ingredients.size() - 1)
                    {
                        std::cout << ", ";
                    }
                }
                std::cout << std::endl;
            }
        }
        else if (choice == 4)
        {
            std::string name;
            std::cout << "재료 이름: ";
            std::cin.ignore(10000, '\n');
            std::getline(std::cin, name);

            std::vector<PotionRecipe> recipes = myWorkshop.searchRecipeByIngredient(name);

            // 재료가 포함된 레시피 찾지 못함
            if (recipes.size() == 0)
            {
                std::cout << "해당 재료가 포함된 레시피가 없습니다." << std::endl;
            }
            // 레시피 찾음
            else
            {
                std::cout << "재료가 포함된 물약 목록: " << std::endl;
                for (size_t i = 0; i < recipes.size(); ++i)
                {
                    std::cout << " - " << recipes[i].potionName << std::endl;
                }
            }
        }
        else if (choice == 5)
        {
            std::string name;
            std::cout << "지급 받고 싶은 물약 이름을 입력하세요: ";
            std::cin.ignore(10000, '\n');
            std::getline(std::cin, name);

            myWorkshop.dispensePotion(name);
        }
        else if (choice == 6)
        {
            std::string name;
            std::cout << "반납할 물약 이름을 입력하세요: ";
            std::cin.ignore(10000, '\n');
            std::getline(std::cin, name);

            myWorkshop.returnPotion(name);
        }
        else if (choice == 7)
        {
            std::string name;
            std::cout << "재고를 확인할 물약 이름을 입력하세요: ";
            std::cin.ignore(10000, '\n');
            std::getline(std::cin, name);

            myWorkshop.getStock(name);
        }
        else if (choice == 8)
        {
            std::cout << "공방 문을 닫습니다..." << std::endl;
            break;
        }        
        else
        {
            std::cout << "잘못된 선택입니다. 다시 시도하세요." << std::endl;
        }
    }

    return 0;
}