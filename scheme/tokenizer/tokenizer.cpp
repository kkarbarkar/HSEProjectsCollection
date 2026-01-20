#include <tokenizer.h>
#include <error.h>

Tokenizer::Tokenizer(std::istream* in) : stream_(in), is_end_(false) {
    Next();
}

bool Tokenizer::IsEnd() const {
    return is_end_;
}

void Tokenizer::Next() {
    while (std::isspace(stream_->peek()) && stream_->peek() != EOF) {
        stream_->get();
    }

    if (stream_->peek() == EOF) {
        is_end_ = true;
        return;
    }

    char symb = stream_->peek();

    if (symb == '\'') {
        stream_->get();
        curr_ = QuoteToken{};
        return;
    }

    if (symb == '.') {
        stream_->get();
        curr_ = DotToken{};
        return;
    }

    if (symb == '(') {
        stream_->get();
        curr_ = BracketToken::OPEN;
        return;
    }

    if (symb == ')') {
        stream_->get();
        curr_ = BracketToken::CLOSE;
        return;
    }

    if (symb == '#') {
        symb = stream_->get();
        if (stream_->peek() == 't' || stream_->peek() == 'f') {
            symb = stream_->get();
            std::string name;
            name += '#';
            name += symb;
            curr_ = SymbolToken{name};
            return;
        }
        throw SyntaxError("Undefined symbol");
    }

    if (std::isdigit(symb)) {
        int value = 0;
        while (std::isdigit(stream_->peek())) {
            symb = stream_->get();
            value = (symb - '0') + value * 10;
        }

        curr_ = ConstantToken{value};
        return;
    }

    if (symb == '+' || symb == '-') {
        symb = stream_->get();
        const int sign = symb == '-' ? -1 : 1;

        if (!std::isdigit(stream_->peek())) {
            std::string name;
            name += symb;
            curr_ = SymbolToken{name};
            return;
        }

        int value = 0;
        while (std::isdigit(stream_->peek())) {
            symb = stream_->get();
            value = (symb - '0') + value * 10;
        }

        value *= sign;
        curr_ = ConstantToken{value};
        return;
    }

    if (std::isalpha(symb) || symb == '<' || symb == '=' || symb == '>' || symb == '*' ||
        symb == '/') {
        std::string name;
        symb = stream_->get();
        name += symb;

        symb = stream_->peek();
        while (std::isalpha(symb) || symb == '<' || symb == '=' || symb == '>' || symb == '*' ||
               symb == '/' || symb == '#' || std::isdigit(symb) || symb == '?' || symb == '!' ||
               symb == '-') {
            name += stream_->get();
            symb = stream_->peek();
        }

        curr_ = SymbolToken{name};
        return;
    }

    throw SyntaxError("Undefined symbol");
}

Token Tokenizer::GetToken() {
    if (is_end_) {
        throw SyntaxError("No token");
    }
    return curr_;
}

bool SymbolToken::operator==(const SymbolToken& other) const {
    return name == other.name;
}

bool QuoteToken::operator==(const QuoteToken&) const {
    return true;
}

bool DotToken::operator==(const DotToken&) const {
    return true;
}

bool ConstantToken::operator==(const ConstantToken& other) const {
    return value == other.value;
}
