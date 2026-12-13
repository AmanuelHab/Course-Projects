const { TokenTypes } = require('./lexer');

class MathParser {
    constructor(lexer) {
        this.lexer = lexer;
        this.currToken = this.lexer.nextToken();
    }

    advance() {
        this.currToken = this.lexer.nextToken();
    }

    describe(token) {
        if (token.type === TokenTypes.EOF) return 'end of input';
        return `'${token.value}' at line ${token.line}, column ${token.column}`;
    }

    // Consume the current token if it has the expected type
    eat(type) {
        if (this.currToken.type !== type) {
            throw new Error(`Expected ${type} but got ${this.describe(this.currToken)}`);
        }
        const token = this.currToken;
        this.advance();
        return token;
    }

    isOperator(...ops) {
        return this.currToken.type === TokenTypes.OPERATOR &&
               ops.includes(this.currToken.value);
    }

    parse() {
        const tree = this.expression();
        if (this.currToken.type !== TokenTypes.EOF) {
            throw new Error(`Unexpected token ${this.describe(this.currToken)}`);
        }
        return tree;
    }

    // expression -> term (('+' | '-') term)*
    expression() {
        let node = this.term();
        while (this.isOperator('+', '-')) {
            const op = this.currToken.value;
            this.advance();
            const right = this.term();
            node = { type: 'BinaryOp', op, left: node, right };
        }
        return node;
    }

    // term -> factor (('*' | '/') factor)*
    term() {
        let node = this.factor();
        while (this.isOperator('*', '/')) {
            const op = this.currToken.value;
            this.advance();
            const right = this.factor();
            node = { type: 'BinaryOp', op, left: node, right };
        }
        return node;
    }

    // factor -> NUMBER | ('+' | '-') factor | '(' expression ')'
    factor() {
        const token = this.currToken;

        if (token.type === TokenTypes.NUMBER) {
            this.advance();
            return { type: 'Number', value: parseFloat(token.value) };
        }

        if (this.isOperator('+', '-')) {
            this.advance();
            return { type: 'UnaryOp', op: token.value, operand: this.factor() };
        }

        if (token.type === TokenTypes.LPAREN) {
            this.advance();
            const node = this.expression();
            this.eat(TokenTypes.RPAREN);
            return node;
        }

        throw new Error(`Unexpected token ${this.describe(token)}`);
    }
}

module.exports = { MathParser };