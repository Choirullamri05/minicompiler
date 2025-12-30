#include <vector>
#include "Lexer.h"
#include "Parser.h"
#include "Semantic.h"
#include "Interpreter.h"

int main()
{
    try
    {
        // Source code SimpleLang
        std::string sourceCode = R"(
        int x;
        int y;

        x = 10;
        y = (x + 5) * 2;

        print y;
        )";

        std::cout << "Source Code:\n"
                  << sourceCode << "\n";

        // Phase 1: Lexical Analysis
        Lexer lexer(sourceCode);
        std::vector<Token> tokens = lexer.tokenize();

        // Phase 2: Parsing
        Parser parser(tokens);
        auto ast = parser.parse();

        // Phase 3: Semantic Analysis
        SemanticAnalyzer semantic;
        semantic.analyze(*ast);

        // Phase 4: Interpretation
        Interpreter interpreter;
        interpreter.execute(*ast);
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
