//------------------------------------------------------------------------------
// wk11_new_demo.cpp
// 
// Demos 3 potential problems
//      1) A base class needs virtual destructor
//      2) If you allocate an array with new, you must use delete[]
//      3) You have to delete each element in a container:
//          std::vector .clear(), .pop_back do not invoke element destructor
//------------------------------------------------------------------------------

#include <iostream>
#include <string>
#include <vector>

//------------------------------------------------------------------------------
// base class
//------------------------------------------------------------------------------
class BaseClass
{
public:
    std::string* pStr;
    int i;

    // track number of class instances allocated/deallocated
    static int newCount;
    static int deleteCount;

    // constructor
    BaseClass() : i(0)
    {
        pStr = new std::string[100];
        newCount++;
        pStr[0] = "LC=LC=LC=LC=";
        std::cout << "BaseClass constructor: \n";
        std::cout << "\tthis = 0x" << this << "\n";
        std::cout << "\tpStr = 0x" << pStr << "\n";
        std::cout << "new count  = " << newCount << "\n";
    }

    // needs virtual destructor
    virtual ~BaseClass()
    //~BaseClass()
    {
        std::cout << "BaseClass destructor: this = 0x" << this << "\n";

        // invoke std::string destructor
        //delete pStr;
        delete[] pStr;

        // track deletions
        deleteCount++;
        std::cout << "delete count  = " << deleteCount << "\n";
    }
};

// initialize static members
int BaseClass::newCount = 0;
int BaseClass::deleteCount = 0;

//------------------------------------------------------------------------------
// derived class
//------------------------------------------------------------------------------
class DerivedClass : public BaseClass
{
public:
    int* pTag;

    // constructor
    DerivedClass()
    {
        pTag = new int(65);
        std::cout << "DerivedClass constructor: \n";
        std::cout << "\tthis = 0x" << this << "\n";
        //std::cout << "\tpTag = " << pTag << " *pTag = " << *pTag << "\n";
    }

    // destructor
    ~DerivedClass()
    {
        std::cout << "DerivedClass destructor: this = 0x" << this << "\n";
        delete pTag;
    }
};

//------------------------------------------------------------------------------
// constants
//------------------------------------------------------------------------------
const int VECTOR_N_ELEMENTS = 2;

//------------------------------------------------------------------------------
// local function prototypes
//------------------------------------------------------------------------------
void buildVector();

//------------------------------------------------------------------------------
// entry point
//------------------------------------------------------------------------------
int main()
{
    buildVector();

    std::cout << "\nTotals: \n";
    std::cout << "\tnew count: " << BaseClass::newCount << "\n";
    std::cout << "\tdelete count = " << BaseClass::deleteCount << "\n";
}

//------------------------------------------------------------------------------
// add elements to a vector of pointers
//------------------------------------------------------------------------------
void buildVector()
{
    std::vector<BaseClass*> vpAB;

    for (int i = 0; i < VECTOR_N_ELEMENTS; i++)
    {
        DerivedClass* pABD = new DerivedClass;
        pABD->i = i;
        std::cout << "push_back(0x" << pABD << ") with i = " << i << "\n\n";
        vpAB.push_back(pABD);
    }

    //vpAB.clear();
    while (!vpAB.empty())
    {
        std::cout << "\ndelete " << vpAB.back() << "\n";
        std::cout << "0x" << vpAB.back()
            << ".pop_back() with i = " << vpAB.back()->i << "\n\n";

        delete vpAB.back();
        vpAB.pop_back();
    }
}