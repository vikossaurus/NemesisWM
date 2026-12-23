# NEMESIS Desktop Lite

Primeiro protótipo de um ambiente gráfico independente, feito em C + Xlib.
É um window manager mínimo: gere janelas, abre um menu com clique direito e
tem atalhos de teclado. Não depende de XFCE, IceWM, GNOME ou KDE.

## Requisitos

Debian/Ubuntu com Xorg:
```sh
sudo apt update
sudo apt install build-essential cmake libx11-dev xorg xinit xterm xserver-xephyr
```

Para compilar:
```sh
unzip NEMESIS_Desktop_Lite.zip
cd NEMESIS_Desktop_Lite
cmake -S . -B build -DCMAKE_BUILD_TYPE=MinSizeRel
cmake --build build -j1
```

## Testar sem substituir o ambiente atual

```sh
./scripts/run_xephyr.sh
```
Na janela de teste:
- Clique direito no fundo para abrir o menu.
- `Alt + Enter` abre o terminal.
- `Alt + Shift + Q` termina o NEMESIS.

## Arrancar numa sessão X independente

Guarda o trabalho antes. Sai da sessão gráfica atual e, numa consola TTY
(`Ctrl+Alt+F3`), inicia sessão com o teu utilizador e executa:
```sh
cd ~/NEMESIS_Desktop_Lite
./scripts/start_nemesis.sh
```
Para sair do NEMESIS usa `Alt + Shift + Q`. O comando `startx` termina.

Não substitui automaticamente o gestor de login nem altera o arranque do Debian.

## Configuração

Edita `config/nemesis.yml`. O protótipo lê `terminal`, `title`, `background`,
`foreground`, `accent` e pares `- name` / `command` no menu. É um subconjunto
simples de YAML, não um parser YAML completo. Os nomes de aplicações dependem
do que tens instalado.

## Memória

O código do NEMESIS é pequeno e foi compilado com otimização de tamanho.
30 MB de RSS é uma meta a medir, não uma garantia. O Xorg, Debian e programas
abertos usam memória adicional. Em 512 MB, usa Debian minimal, sem compositor
e poucas aplicações. Este protótipo não inclui painel, gestor de ficheiros
próprio, notificações nem serviços residentes.
