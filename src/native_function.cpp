#include "native_function.hpp"
#include "interpreter.hpp"
#include "token.hpp"

using std::cout, std::endl;

int HeapSize::arity()
{
    return 0;
}

LoxObject HeapSize::call(
    Interpreter& interpreter,
    const std::vector<LoxObject>& arguments)
{
    return static_cast<double>(interpreter.getHeapSize());
}

int DumpAllEnv::arity()
{
    return 0;
}

LoxObject DumpAllEnv::call(
    Interpreter &interpreter, const std::vector<LoxObject> &arguments
)
{

    cout << "Global Enviroment:" << endl;
    interpreter.getGlobals()->dump();

    std::vector<Environment*> envs = interpreter.getEnvs();

    for(int i=0; i < envs.size(); i++)
    {
        cout << "\nEnvironment: " << i + 1 << endl;
        envs[i]->dump();
    }

    return Nil{};
}
