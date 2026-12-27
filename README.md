# Universal Disc

**Uma ponte entre os discos físicos de jogos e os jogos no PC.**

![Status](https://img.shields.io/badge/Status-Em%20desenvolvimento-yellow)
![Versão](https://img.shields.io/badge/Versão-0.3-blue)
![Sistema](https://img.shields.io/badge/Sistema-Windows%2011-0078D4)
![Linguagem](https://img.shields.io/badge/Linguagem-C%2B%2B-00599C)
![Framework](https://img.shields.io/badge/Framework-Qt%206-41CD52)

---

## Sobre o projeto

O **Universal Disc** é uma aplicação desenvolvida em C++ com Qt 6 para Windows 11. Seu objetivo é criar uma plataforma capaz de detectar, ler e identificar jogos presentes em mídias físicas, procurando soluções externas que possibilitem sua preparação e, quando tecnicamente viável, sua execução em um computador.

O projeto é inspirado no funcionamento do **[Quiver Launcher](https://github.com/QuiverLauncher/quiver-launcher)**, adaptando o conceito de gerenciamento e integração de projetos de jogos a uma proposta diferente: utilizar discos físicos como ponto de partida.

Enquanto o Quiver Launcher começa pelos projetos e jogos que o usuário pretende instalar, o Universal Disc pretende começar pelo disco físico que o usuário insere no computador.

A partir dessa mídia, a aplicação deverá realizar automaticamente as etapas de detecção, leitura, análise e identificação do jogo. Em seguida, deverá procurar projetos externos, especialmente no GitHub, que ofereçam recompilações, ports, recriações ou outras soluções compatíveis.

Quando encontrar uma solução adequada, o Universal Disc deverá verificar seus requisitos e compatibilidade e, quando possível, automatizar os processos necessários de preparação, instalação e compilação. Por fim, deverá organizar os jogos e as respectivas soluções em uma biblioteca centralizada, permitindo sua inicialização quando houver uma implementação funcional.

**A ideia central é transformar um disco físico no ponto de partida para encontrar e preparar uma possível forma de executar seu jogo no PC.**

É importante destacar que ler um disco não significa necessariamente conseguir identificar, reconstruir ou executar o jogo nele armazenado. Cada plataforma possui características técnicas próprias, e nem todos os jogos possuem projetos compatíveis com computadores.

## Capturas de tela

### Interface principal — versão 0.3

![Interface principal do Universal Disc](assets/screenshots/universal-disc-v0.3.png)

## Visão e funcionamento

A visão oficial do Universal Disc é desenvolver uma plataforma que:

1. Detecte automaticamente unidades ópticas e discos físicos inseridos.
2. Leia e analise a estrutura e os arquivos disponíveis na mídia.
3. Identifique os jogos e suas respectivas plataformas.
4. Procure projetos de recompilação, ports e recriações, principalmente no GitHub.
5. Verifique a compatibilidade, os requisitos e as dependências dos projetos encontrados.
6. Automatize a preparação, instalação e compilação quando tecnicamente e legalmente possível.
7. Organize os jogos e suas soluções em uma biblioteca centralizada.
8. Permita iniciar os jogos quando existir uma solução funcional e compatível.

### Diferença em relação ao Quiver Launcher

| Quiver Launcher | Universal Disc |
|---|---|
| Começa pelos projetos e jogos que o usuário deseja instalar. | Começa pelo disco físico inserido pelo usuário. |
| Gerencia projetos e instalações de jogos. | Detecta, analisa e identifica mídias físicas. |
| Utiliza projetos disponíveis para preparar jogos. | Procura projetos compatíveis com o jogo identificado no disco. |
| Organiza e disponibiliza os jogos gerenciados. | Pretende organizar os jogos identificados e as soluções encontradas. |

O Quiver Launcher é uma referência de conceito e funcionamento, não um projeto com o qual o Universal Disc pretende competir ou entrar em conflito.

## Objetivos

- Detectar unidades ópticas e mídias físicas.
- Ler e analisar diferentes estruturas de discos.
- Identificar jogos, plataformas e versões.
- Pesquisar projetos externos de recompilação, ports e recriações.
- Verificar requisitos e compatibilidade.
- Integrar ferramentas externas.
- Automatizar processos de preparação, instalação e compilação quando possível.
- Criar uma biblioteca centralizada.
- Disponibilizar opções de inicialização para jogos compatíveis.

## Plataformas pretendidas

| Plataforma | Objetivo |
|---|---|
| PC | Leitura e identificação de jogos em discos de computador. |
| PlayStation até PS4 | Investigar a leitura e identificação de mídias físicas. |
| Xbox até Xbox One | Investigar a leitura e identificação de mídias físicas. |
| PlayStation 5 | Possível suporte futuro, sujeito a limitações técnicas. |
| Xbox Series X/S | Possível suporte futuro, sujeito a limitações técnicas. |

A inclusão de uma plataforma na lista não representa garantia de execução dos seus jogos no Windows.

## Arquitetura planejada

| Módulo | Responsabilidade |
|---|---|
| Disc Scanner | Detectar unidades ópticas e mídias físicas. |
| File System Reader | Analisar os sistemas de arquivos dos discos. |
| Game Identifier | Identificar jogos e suas respectivas plataformas. |
| Project Discovery | Pesquisar projetos externos compatíveis. |
| Compatibility Manager | Verificar requisitos e compatibilidade. |
| Reconstruction Manager | Gerenciar processos de preparação e reconstrução. |
| Game Builder | Integrar processos de compilação quando disponíveis. |
| Game Library | Organizar e armazenar os jogos identificados. |
| Game Launcher | Disponibilizar a inicialização das soluções compatíveis. |

## Tecnologias utilizadas

- **C++** — linguagem principal.
- **Qt 6** — interface gráfica.
- **Visual Studio Community 2022** — ambiente de desenvolvimento e compilador MSVC.
- **CMake** — configuração da compilação.
- **Ninja** — sistema de build.
- **Windows 11** — sistema operacional de desenvolvimento e execução.
- **Git e GitHub** — controle de versão e hospedagem do código.

## Estado atual do desenvolvimento

### Implementado na versão 0.3

- Interface gráfica desenvolvida com Qt Widgets.
- Tema visual escuro.
- Detecção básica de unidades ópticas utilizando a API do Windows.
- Exibição das unidades encontradas.
- Atualização manual da detecção.
- Obtenção de informações disponíveis sobre os volumes.
- Biblioteca de jogos.
- Armazenamento de informações em formato JSON.

### Planejado para as próximas versões

- Detecção automática de inserção e remoção de discos.
- Leitura e análise de diferentes sistemas de arquivos.
- Identificação de jogos e plataformas.
- Pesquisa automatizada de projetos no GitHub.
- Verificação de compatibilidade e requisitos.
- Integração com projetos de recompilação, ports e recriações.
- Gerenciamento de processos de preparação, instalação e compilação.
- Inicialização de jogos através da biblioteca.
- Ampliação do suporte a diferentes plataformas.

## Inspirações e referências

### Quiver Launcher

[Quiver Launcher — GitHub](https://github.com/QuiverLauncher/quiver-launcher)

Referência para o conceito de gerenciamento, integração, configuração e inicialização de projetos de jogos. O Universal Disc pretende adaptar essa abordagem, utilizando o disco físico como ponto inicial.

### Let's Go Recomp

[Let's Go Recomp — GitHub](https://github.com/raulzrrs/letsgo-recomp)

Referência técnica para compreender projetos de recompilação estática aplicados a jogos específicos. Demonstra que determinadas soluções podem reconstruir jogos para outras plataformas quando existem os dados e os requisitos necessários.

## Limitações técnicas

- A leitura de um disco não garante a identificação do jogo.
- A identificação de um jogo não garante a existência de um projeto compatível.
- A existência de um projeto compatível não garante que o jogo possa ser reconstruído ou executado.
- Alguns projetos dependem de arquivos específicos, ferramentas adicionais e versões determinadas.
- Discos de consoles podem utilizar sistemas de arquivos, criptografia e mecanismos de autenticação próprios.
- Um executável comercial não contém necessariamente o código-fonte necessário para uma recompilação.
- A execução de jogos originalmente desenvolvidos para consoles no Windows não é garantida.

O projeto não pretende contornar mecanismos de proteção, autenticação ou criptografia.

## Objetivo acadêmico e declaração de responsabilidade

O **Universal Disc é um projeto desenvolvido no âmbito de uma Prova de Aptidão Profissional (PAP)**, com finalidade exclusivamente educativa, experimental e demonstrativa.

O principal objetivo deste trabalho é aplicar e demonstrar os conhecimentos adquiridos durante a formação acadêmica, explorando conceitos de programação, desenvolvimento de software, sistemas operacionais, sistemas de arquivos e integração de ferramentas.

O Universal Disc é um projeto independente e **não tem a intenção de entrar em conflito com outros criadores, desenvolvedores, empresas ou projetos existentes**. Não pretende competir de forma desleal, prejudicar, substituir ou desvalorizar o trabalho de terceiros.

Projetos externos utilizados como referência ou em possíveis integrações serão reconhecidos, respeitando os seus autores, créditos, licenças e condições de utilização. A referência a outros projetos não representa necessariamente uma parceria, associação ou aprovação oficial dos seus criadores.

Este trabalho não tem como objetivo distribuir jogos comerciais, disponibilizar cópias não autorizadas ou infringir direitos autorais. A utilização de arquivos, ferramentas e recursos externos deverá respeitar a legislação aplicável e os termos estabelecidos pelos respectivos detentores de direitos.

A finalidade deste projeto é exclusivamente acadêmica: estudar, experimentar e demonstrar possibilidades tecnológicas relacionadas à leitura de mídias físicas, identificação de jogos e integração com soluções desenvolvidas por terceiros.

**O Universal Disc é, portanto, um projeto acadêmico independente, desenvolvido no âmbito de uma PAP, com respeito ao trabalho, aos direitos e à propriedade intelectual de outros criadores.**

## Roadmap

- [x] Criar a estrutura inicial da aplicação.
- [x] Desenvolver a interface gráfica com Qt 6.
- [x] Implementar a detecção básica de unidades ópticas.
- [x] Criar a biblioteca de jogos.
- [x] Implementar o armazenamento da biblioteca em JSON.
- [ ] Melhorar a detecção de mídias físicas.
- [ ] Desenvolver a leitura dos sistemas de arquivos.
- [ ] Implementar a identificação de jogos.
- [ ] Desenvolver a pesquisa de projetos externos.
- [ ] Implementar o gerenciamento de compatibilidade.
- [ ] Integrar processos de preparação e compilação.
- [ ] Desenvolver o sistema de inicialização.
- [ ] Expandir o suporte a diferentes plataformas.

## Requisitos de desenvolvimento

- Windows 11.
- Visual Studio Community 2022.
- Qt 6 com suporte ao MSVC 2022.
- CMake.
- Ninja.

### Configuração utilizada

- Qt 6.12.0.
- MSVC 2022 x64.
- CMake.
- Ninja.
- Configuração `x64-Debug`.

### Compilação

Na pasta principal do projeto, configure a compilação:

```bash
cmake -S . -B build -G Ninja -DCMAKE_PREFIX_PATH="C:/Qt/6.12.0/msvc2022_64"
```

Compile:

```bash
cmake --build build
```

Os caminhos podem precisar ser ajustados de acordo com a instalação do Qt e a configuração do ambiente.

## Autor

Desenvolvido como parte de uma **Prova de Aptidão Profissional (PAP)**.

**Projeto:** Universal Disc  
**Versão atual:** 0.3  
**Linguagem:** C++  
**Framework:** Qt 6  
**Sistema operacional:** Windows 11

---

*Universal Disc — do disco físico à descoberta de possíveis formas de jogar no PC.*
