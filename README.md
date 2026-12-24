# ksnip (versão modificada)

Ferramenta de captura de tela com anotações, feita em Qt. Esta é uma versão modificada do
[ksnip](https://github.com/ksnip/ksnip) 1.11.0, criado por Damir Porobic, com melhorias inspiradas no FastStone Capture.

Este repositório não é o projeto oficial. Os pacotes e as lojas do ksnip oficial (Snap, Flatpak, AUR, Releases)
**não** contêm as mudanças descritas aqui.

![Editor do ksnip no tema escuro, com três abas e anotações sobre uma imagem](docs/ksnip.png)

## Instalação

Baixe o arquivo da versão mais recente em [Releases](https://github.com/diegofurukawa/ksnip/releases/latest).
Os pacotes são para computadores de 64 bits (x86_64).

### Pop!_OS e Ubuntu 22.04: arquivo `.deb`

Abra o arquivo com dois cliques e clique em Instalar, ou use o terminal na pasta do download:

```
sudo apt install ./ksnip_*_amd64.deb
```

Ele substitui o ksnip oficial, se estiver instalado, e mantém suas configurações.
O pacote também foi testado no Ubuntu 24.04 e no Debian 12. Para remover: `sudo apt remove ksnip`.

### Outras distribuições: AppImage

Não precisa instalar. Nas propriedades do arquivo, permita a execução como programa e abra com dois cliques, ou:

```
chmod +x ksnip-*-x86_64.AppImage
./ksnip-*-x86_64.AppImage
```

Testado no Ubuntu 22.04 e 24.04, no Debian 12 e no Fedora 45. Sistemas anteriores ao Ubuntu 22.04 não são compatíveis.

### Atualizar

Não há atualização automática. Baixe a versão nova e instale por cima, ou substitua o AppImage.
Feche o ksnip pelo menu `Arquivo > Sair` antes de abrir a versão nova.

## O que muda em relação ao original

**Abas: capturar agora, salvar depois**
* Ao fechar com várias abas não salvas, o ksnip pergunta uma única vez.
* É possível duplicar a aba atual e fechar de uma vez todas as abas já salvas.
* **Fechar todas as abas**, no menu Editar e no menu de cada aba, pergunta uma única vez. Ao fechar uma aba com outras não salvas, **Descartar todas** fecha todas as não salvas com um clique.
* A janela encaixa na metade da tela com `Super+←` e `Super+→` e continua encaixada depois de uma nova captura.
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
| Selecionar tudo | `Ctrl+A` |
| Selecionar área | `Ctrl+Shift+A` |
| Recortar a seleção | `Ctrl+X` |
| Copiar a seleção, ou a imagem inteira | `Ctrl+C` |
| Colar em nova aba | `Ctrl+V` |
| Colar na imagem atual | `Ctrl+Shift+V` |
| Salvar | `Ctrl+S` |
| Salvar como (no original, `Ctrl+Shift+S`) | `Alt+S` |
| Salvar tudo | `Ctrl+Shift+S` |
| Duplicar aba | `Alt+C` |
| Fechar abas salvas | `Ctrl+Shift+W` |
| Abrir pasta | `Ctrl+Shift+O` |
| Excluir arquivo | `Ctrl+Del` |

Os seis primeiros podem ser alterados em `Opções > Configurações > Teclas de Atalho > Editor`.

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

## Compilar e publicar

### Gerar os pacotes

Só é preciso ter o Docker. O comando compila, roda os testes e deixa o `.deb` e o AppImage em `build/packages`:

```
git clone https://github.com/diegofurukawa/ksnip
cd ksnip
packaging/build.sh mod1
```

`mod1` é o sufixo da versão. As dependências e versões usadas estão no [Dockerfile](packaging/Dockerfile), que também
serve de referência para compilar sem Docker.

### Publicar uma versão

Uma tag com a versão do projeto e um sufixo faz o GitHub compilar, testar e publicar os pacotes na página Releases:

```
git tag v1.11.0-mod2
git push origin v1.11.0-mod2
```

Para apenas conferir se os pacotes são gerados, use `Actions > Release > Run workflow`. Nada é publicado nesse caso.

As mudanças foram compiladas e testadas no Linux com X11 e Qt 5. Windows, macOS, Wayland e Qt 6 não foram testados.

## Mais informações

Os demais recursos, os tipos de captura por sistema, o plugin de OCR e os problemas conhecidos estão no
[README do projeto original](https://github.com/ksnip/ksnip#readme).

Se um problema também ocorre no ksnip oficial, relate-o [lá](https://github.com/ksnip/ksnip/issues).
Para apoiar financeiramente o desenvolvimento do ksnip, veja também a página do projeto original.

## Licença e créditos

O ksnip é software livre, de autoria de Damir Porobic e colaboradores, distribuído sob a GNU General Public License.
Esta versão, modificada em dezembro de 2026, segue a mesma licença. Veja [LICENSE.txt](LICENSE.txt).
