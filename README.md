# campo-minado

Um jogo simples de campo minado feito em C para usuários de *Linux*.

![Game](assets/game.gif)

## Como Instalar
Primeiro passo: Instale as dependências necessárias
```bash
sudo apt install build-essential git
```

Segundo passo: Clone o projeto usando git
```bash
git clone https://github.com/flameastro/campo-minado.git
```

Terceiro passo: Abra o diretório e builda o projeto usando `make`
```bash
cd campo-minado
make
```

Quarto passo: Execute o jogo com o `make run` para gerar o executável utilizando o compilador `gcc`
```bash
make run
```

## Como Jogar
> [!TIP]
> Utilize uma fonte monoespaçada no terminal para que o tabuleiro fique com as proporções certas

Depois de rodar o comando `make run`, deve aparecer uma tela pedindo para escolher o nível de dificuldade. Escolha um nível entre os 3 disponíveis
```txt
Escolha a dificuldade (1-3)
---------------------------
1 - Fácil
2 - Médio
3 - Difícil
---------------------------
```

Depois disso, aparecerá um tabuleiro `10x10`. Você tem duas opções para cada jogada: **cavar** um quadrado ou **colocar/remover bandeira**.
```txt
    0   1   2   3   4   5   6   7   8   9
  -----------------------------------------
A |   |   |   |   |   |   |   |   |   |   | 
  -----------------------------------------
B |   |   |   |   |   |   |   |   |   |   | 
  -----------------------------------------
C |   |   |   |   |   |   |   |   |   |   | 
  -----------------------------------------
D |   |   |   |   |   |   |   |   |   |   | 
  -----------------------------------------
E |   |   |   |   |   |   |   |   |   |   | 
  -----------------------------------------
F |   |   |   |   |   |   |   |   |   |   | 
  -----------------------------------------
G |   |   |   |   |   |   |   |   |   |   | 
  -----------------------------------------
H |   |   |   |   |   |   |   |   |   |   | 
  -----------------------------------------
I |   |   |   |   |   |   |   |   |   |   | 
  -----------------------------------------
J |   |   |   |   |   |   |   |   |   |   | 
  -----------------------------------------
"c" para cavar | "b" para colocar/remover bandeira: 
```

Se você entrar com `c`, por exemplo, aparecerá outra mensagem dizendo em que posição do tabuleiro você deseja jogar. É permitido apenas jogadas de `A` até `J` para **LINHAS** e `0` até `9` para as **COLUNAS**. 

Exemplos de jogadas válidas são:
- `A0`
- `B4`
- `F7`
- `E4`

Seu objetivo é não tocar em nenhuma bomba e descobrir todos os quadrados sem bomba do tabuleiro. Boa sorte!
