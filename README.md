# ksnip (versão modificada)

Ferramenta de captura de tela com anotações, feita em Qt. Esta é uma versão modificada do
[ksnip](https://github.com/ksnip/ksnip) 1.11.0, criado por Damir Porobic, com melhorias inspiradas no FastStone Capture.

Este repositório não é o projeto oficial. Os pacotes e as lojas do ksnip oficial (Snap, Flatpak, AUR, Releases)
**não** contêm as mudanças descritas aqui.

![Editor do ksnip no tema escuro, com três abas e anotações sobre uma imagem](docs/ksnip.png)

## O que muda em relação ao original

**Abas: capturar agora, salvar depois**
* Ao fechar com várias abas não salvas, o ksnip pergunta uma única vez.
* É possível duplicar a aba atual e fechar de uma vez todas as abas já salvas.
* "Salvar tudo" não grava mais várias capturas no mesmo arquivo quando a opção de sobrescrever está ligada.

**Atalhos globais**
* Perfil FastStone, baseado na tecla Print, em `Opções > Configurações > Teclas de Atalho`.
* Alerta para atalhos repetidos e aviso quando um atalho não pôde ser registrado.

**Visual**
* Aparência baseada no tema do Pop!_OS, nas versões escura e clara. O tema "Sistema" segue a preferência do desktop.
* Ícones redesenhados, barra principal mais enxuta com a ação "Nova" em destaque, e novas abas e janela de Configurações.
* O tema "Clássico", em `Opções > Configurações > Aplicação`, mantém as cores e os controles anteriores.

**Captura e arquivos**
* Repetir a última captura pelo menu, pelo ícone da bandeja ou por atalho.
* Curinga `@` no nome do arquivo, que gera caracteres aleatórios.

A lista de mudanças está no [CHANGELOG](CHANGELOG.md).

## Atalhos

### Captura

Os atalhos globais funcionam no Windows e no Linux com X11. No Wayland eles não estão disponíveis.

| Captura | Padrão | Perfil FastStone |
|---|---|---|
| Área retangular | `Alt+Shift+R` | `Ctrl+Print` |
| Última área retangular | `Alt+Shift+L` | `Ctrl+Alt+Shift+Print` |
| Tela cheia | `Alt+Shift+F` | `Print` |
| Tela atual | `Alt+Shift+C` | |
| Janela ativa | `Alt+Shift+A` | `Alt+Print` |
| Janela sob o mouse (não disponível no X11) | `Alt+Shift+U` | `Shift+Print` |
| Portal | `Alt+Shift+T` | |
| Repetir última captura | `Alt+Shift+P` | `Alt+Shift+P` |

O perfil FastStone não vem ativado. Clique em **Perfil FastStone** e depois em **OK**.

No GNOME, `Print` e `Alt+Print` já pertencem à captura de tela do sistema. Desative esses atalhos nas
configurações de teclado antes de usá-los no ksnip, pois o aviso de atalho ocupado pode não aparecer nesse caso.

### Editor

| Comando | Atalho |
|---|---|
| Salvar | `Ctrl+S` |
| Salvar como (no original, `Ctrl+Shift+S`) | `Alt+S` |
| Salvar tudo | `Ctrl+Shift+S` |
| Duplicar aba | `Alt+C` |
| Fechar abas salvas | `Ctrl+Shift+W` |
| Abrir pasta | `Ctrl+Shift+O` |
| Excluir arquivo | `Ctrl+Del` |

## Nome dos arquivos

Em `Opções > Configurações > Aplicação > Salvar`, o nome aceita estes curingas:

| Curinga | Resultado |
|---|---|
| `$Y`, `$M`, `$D` | ano, mês e dia |
| `$h`, `$m`, `$s` | hora, minuto e segundo |
| `$T` | horário no formato hhmmss |
| `####` | contador: 0001, 0002... |
| `@` | um caractere aleatório (0-9, a-z, A-Z) |

Usado junto com `@`, o contador `#` sempre começa em 1.

## Compilar no Ubuntu 22.04 e derivados

Esta versão não tem pacotes prontos. Os passos abaixo usam Qt 5.

**1. Dependências**

```
sudo apt install git g++ cmake extra-cmake-modules qtbase5-dev qtbase5-private-dev \
  libqt5svg5-dev libqt5x11extras5-dev qttools5-dev qttools5-dev-tools \
  libx11-dev libxext-dev libxcb-xfixes0-dev
```

**2. kColorPicker e kImageAnnotator**

O ksnip exige kImageAnnotator 0.7.1 ou mais recente; o pacote do Ubuntu 22.04 é antigo demais.

```
git clone --depth 1 --branch v0.3.1 https://github.com/ksnip/kColorPicker
cmake -S kColorPicker -B kColorPicker/build -DCMAKE_BUILD_TYPE=Release -DBUILD_EXAMPLE=OFF
cmake --build kColorPicker/build
sudo cmake --install kColorPicker/build

git clone --depth 1 --branch v0.7.1 https://github.com/ksnip/kImageAnnotator
cmake -S kImageAnnotator -B kImageAnnotator/build -DCMAKE_BUILD_TYPE=Release -DBUILD_EXAMPLE=OFF
cmake --build kImageAnnotator/build
sudo cmake --install kImageAnnotator/build
```

**3. ksnip**

```
git clone https://github.com/diegofurukawa/ksnip
cd ksnip
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
sudo cmake --install build
```

### Testes

Instale também `libgtest-dev` e `libgmock-dev`.

```
cmake -S . -B build -DBUILD_TESTS=ON
cmake --build build
QT_QPA_PLATFORM=offscreen ctest --test-dir build/tests --output-on-failure
```

As mudanças foram compiladas e testadas no Linux com X11 e Qt 5. Windows, macOS, Wayland e Qt 6 não foram testados.

## Mais informações

Os demais recursos, os tipos de captura por sistema, o plugin de OCR e os problemas conhecidos estão no
[README do projeto original](https://github.com/ksnip/ksnip#readme).

Se um problema também ocorre no ksnip oficial, relate-o [lá](https://github.com/ksnip/ksnip/issues).
Para apoiar financeiramente o desenvolvimento do ksnip, veja também a página do projeto original.

## Licença e créditos

O ksnip é software livre, de autoria de Damir Porobic e colaboradores, distribuído sob a GNU General Public License.
Esta versão, modificada em dezembro de 2026, segue a mesma licença. Veja [LICENSE.txt](LICENSE.txt).
