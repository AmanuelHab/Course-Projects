const TokenTypes = Object.freeze({
    NUMBER: 'NUMBER',
    OPERATOR: 'OPERATOR',
    LPAREN: 'LPAREN',
    RPAREN: 'RPAREN',
    EOF: 'EOF',
});

class Token {
    constructor(type, value, line, column) {
        this.type = type;
        this.value = value;
        this.line = line;
        this.column = column;
    }
}

class MathLexer {
    constructor(text) {
        this.text = text;
        this.pos = 0;
        this.line = 1;
        this.column = 1;
        this.currChar = text.length > 0 ? text[0] : null;
    }

    advance() {
        if (this.currChar === '\n') {
            this.line++;
            this.column = 1;
        } else {
            this.column++;
        }

        this.pos++;
        this.currChar = this.pos < this.text.length ? this.text[this.pos] : null;
    }

    skipSpace() {
        while (this.currChar !== null && /\s/.test(this.currChar)) {
            this.advance();
        }
    }

    readNumber() {
        const startLine = this.line;
        const startColumn = this.column;
        let numString = '';
        let dot = false;

        while (this.currChar !== null && (/[0-9]/.test(this.currChar) || this.currChar === '.')) {
            if (this.currChar === '.') {
                if (dot) {
                    throw new Error(`Invalid number with multiple decimal points at line ${this.line}, column ${this.column}`);
                }
                dot = true;
            }
            numString += this.currChar;
            this.advance();
        }

        if (numString === '.') {
            throw new Error(`Unexpected standalone '.' at line ${startLine}, column ${startColumn}`);
        }
        return new Token(TokenTypes.NUMBER, numString, startLine, startColumn);
    }

    // Returns the next token each time it is called.
    // Once the input is exhausted it keeps returning an EOF token.
    nextToken() {
        this.skipSpace();

        if (this.currChar === null) {
            return new Token(TokenTypes.EOF, null, this.line, this.column);
        }

        if (/[0-9]/.test(this.currChar) || this.currChar === '.') {
            return this.readNumber();
        }

        const line = this.line;
        const column = this.column;
        const ch = this.currChar;

        if (['+', '-', '*', '/'].includes(ch)) {
            this.advance();
            return new Token(TokenTypes.OPERATOR, ch, line, column);
        }
        if (ch === '(') {
            this.advance();
            return new Token(TokenTypes.LPAREN, ch, line, column);
        }
        if (ch === ')') {
            this.advance();
            return new Token(TokenTypes.RPAREN, ch, line, column);
        }

        throw new Error(`Unexpected character '${ch}' at line ${line}, column ${column}`);
    }
}

module.exports = { TokenTypes, Token, MathLexer };