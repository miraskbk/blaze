```
<program> ::= <statement>
```
```
<statement> ::= "return" <expression> ";"
```
```
<expression> ::= <int> | <expression> "+" <expression>
```
IMPLEMENTATION:
```
<expression> ::= <int> { "+" <int> }
```

