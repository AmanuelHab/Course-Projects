const { log, error } = require('console');
const fs = require('fs');
const { MathLexer } = require('./lexer');
const { MathParser } = require('./parser');

// Optional: walk the AST and compute the result
function evaluate(node) {
    switch (node.type) {
        case 'Number':
            return node.value;
        case 'UnaryOp': {
            const v = evaluate(node.operand);
            return node.op === '-' ? -v : v;
        }
        case 'BinaryOp': {
            const l = evaluate(node.left);
            const r = evaluate(node.right);
            switch (node.op) {
                case '+': return l + r;
                case '-': return l - r;
                case '*': return l * r;
                case '/':
                    if (r === 0) throw new Error('Division by zero');
                    return l / r;
            }
        }
    }
    throw new Error(`Unknown node type '${node.type}'`);
}

const fileName = 'code.txt';
try {
    const inputSource = fs.readFileSync(fileName, 'utf8');
    console.log('File Contents:\n', inputSource);

    const lexer = new MathLexer(inputSource);
    const parser = new MathParser(lexer);

    const ast = parser.parse();
    console.log('AST:\n', JSON.stringify(ast, null, 2));
    console.log('Result:', evaluate(ast));
}catch(err){
    error(`Error reading the file(${fileName}): `, err.message)
}
