#include <parser.h>
#include <error.h>

std::shared_ptr<Object> Read(Tokenizer* tokenizer) {
    if (tokenizer->IsEnd()) {
        throw SyntaxError("No more token for parse");
    }

    Token token = tokenizer->GetToken();
    if (ConstantToken* curr = std::get_if<ConstantToken>(&token)) {
        tokenizer->Next();
        return std::make_shared<Number>(curr->value);
    }
    if (SymbolToken* curr = std::get_if<SymbolToken>(&token)) {
        tokenizer->Next();
        return std::make_shared<Symbol>(curr->name);
    }
    if (BracketToken* curr = std::get_if<BracketToken>(&token)) {
        if (*curr == BracketToken::OPEN) {
            tokenizer->Next();
            return ReadList(tokenizer);
        }

        throw SyntaxError("Invalid token");
    }
    if (std::get_if<QuoteToken>(&token)) {
        tokenizer->Next();
        std::shared_ptr<Object> next = Read(tokenizer);
        auto quote_symb = std::make_shared<Symbol>("quote");
        auto quote_args = std::make_shared<Cell>(next, nullptr);
        return std::make_shared<Cell>(quote_symb, quote_args);
    }
    throw SyntaxError("Invalid token");
}

std::shared_ptr<Object> ReadList(Tokenizer* tokenizer) {
    if (tokenizer->IsEnd()) {
        throw SyntaxError("No more token");
    }
    Token token = tokenizer->GetToken();

    if (BracketToken* curr = std::get_if<BracketToken>(&token)) {
        if (*curr == BracketToken::CLOSE) {
            tokenizer->Next();
            return nullptr;
        }
    }

    std::shared_ptr<Object> first = Read(tokenizer);

    if (tokenizer->IsEnd()) {
        throw SyntaxError("No more token");
    }
    token = tokenizer->GetToken();
    if (BracketToken* curr = std::get_if<BracketToken>(&token)) {
        if (*curr == BracketToken::CLOSE) {
            tokenizer->Next();
            return std::make_shared<Cell>(first, nullptr);
        }
    }
    if (std::get_if<DotToken>(&token)) {
        tokenizer->Next();

        std::shared_ptr<Object> second = Read(tokenizer);

        if (tokenizer->IsEnd()) {
            throw SyntaxError("No more token");
        }
        token = tokenizer->GetToken();
        if (BracketToken* curr = std::get_if<BracketToken>(&token)) {
            if (*curr == BracketToken::CLOSE) {
                tokenizer->Next();
                return std::make_shared<Cell>(first, second);
            }
        }
        throw SyntaxError("Invalid cell");
    }

    std::shared_ptr<Object> second = ReadList(tokenizer);
    return std::make_shared<Cell>(first, second);
}