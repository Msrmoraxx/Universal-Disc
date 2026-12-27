# Universal Disc v0.3.0

Aplicação Windows 11 em C++20, Qt 6 e CMake para detetar unidades ópticas, recolher informações acessíveis e catalogar possíveis jogos de PC.

## Novidades da v0.3
- Monitorização automática das unidades ópticas a cada 3 segundos.
- Deteção de alterações no estado do volume, incluindo inserção e remoção de discos quando o Windows disponibiliza essa informação.
- Análise heurística de `autorun.inf`, executáveis `.exe` e instaladores `.msi` na raiz e em pastas de primeiro nível.
- Extração de um possível título a partir da etiqueta do `autorun.inf` ou do nome do ficheiro.
- Adição automática à biblioteca como **Identificação provável**, sem afirmar que qualquer executável é necessariamente um jogo.
- A biblioteca guarda o caminho de origem, o executável encontrado e um identificador do volume.
- Prevenção de entradas duplicadas e leitura compatível com os campos dos ficheiros JSON antigos.
- Versão da aplicação atualizada para 0.3.0.

## Funcionalidades mantidas
- Interface em português.
- Deteção de unidades que o Windows classifica como `DRIVE_CDROM`.
- Leitura da etiqueta e do sistema de ficheiros quando `GetVolumeInformationW` consegue consultá-los.
- Biblioteca JSON local e capas de substituição desenhadas pela aplicação.
- Interface comum para módulos de plataforma.

## Dependências
- Visual Studio com a carga de trabalho **Desenvolvimento para ambiente de trabalho com C++** e Windows 10/11 SDK.
- Qt 6 para MSVC x64, com Core, Gui e Widgets.
- CMake 3.21 ou mais recente.

O Qt e o compilador devem usar a mesma arquitetura e uma toolchain MSVC compatível. A configuração usada neste projeto é Qt `C:\Qt\6.12.0\msvc2022_64`.

## Compilar no Visual Studio
1. Extrai a pasta `UniversalDisc`.
2. Abre o Visual Studio e escolhe **Abrir uma pasta local**.
3. Seleciona a pasta que contém `CMakeLists.txt`.
4. Confirma que `Qt6_DIR` aponta para `C:\Qt\6.12.0\msvc2022_64\lib\cmake\Qt6`.
5. Seleciona a configuração x64-Debug ou x64-Release.
6. Compila o alvo `UniversalDisc`.

Se estiveres a configurar o CMake manualmente, define `CMAKE_PREFIX_PATH` para `C:/Qt/6.12.0/msvc2022_64`.

Para executar a aplicação fora do ambiente do Qt, executa o `windeployqt.exe` da mesma instalação Qt sobre o executável compilado. Exemplo para Debug (ajusta o caminho do executável à tua pasta de build):

```bat
"C:\Qt\6.12.0\msvc2022_64\bin\windeployqt.exe" --debug "caminho\para\UniversalDisc.exe"
```

## Testes recomendados
- Abre a aplicação sem leitor ligado.
- Liga um leitor óptico e confirma que aparece na lista.
- Insere um disco de PC com `autorun.inf` e/ou executáveis/instaladores.
- Aguarda até 3 segundos e confirma se a biblioteca apresenta uma entrada com estado **Identificação provável**.
- Retira o disco e confirma que o estado da unidade é atualizado.
- Volta a inserir o mesmo disco e confirma que não é criada uma entrada duplicada.
- Insere outro disco e verifica se é tratado como um volume diferente.

## Limitações importantes
- A análise do módulo PC é heurística. O nome de um executável ou instalador não confirma que o conteúdo seja um jogo nem identifica necessariamente o título comercial correto.
- A pesquisa limita-se à raiz e às pastas de primeiro nível para evitar uma varredura profunda e lenta.
- A monitorização depende das informações que o Windows disponibiliza para a unidade. Discos que não são montados ou cujo volume não pode ser consultado podem não ser identificados automaticamente.
- PS4 e Xbox One continuam a ser módulos placeholder; não existe identificação real implementada para esses formatos.
- Ler um disco, identificar o seu conteúdo e executar o jogo são capacidades diferentes. Esta versão não executa jogos de consola, não emula consolas, não desencripta discos nem contorna autenticação.

## Estrutura
```text
UniversalDisc/
  CMakeLists.txt
  CMakeSettings.json
  README.md
  src/
    main.cpp
    MainWindow.h
    MainWindow.cpp
    DiscScanner.h
    DiscScanner.cpp
    GameLibrary.h
    GameLibrary.cpp
    platforms/
      IPlatformModule.h
      PCModule.h
      PCModule.cpp
      PS4Module.h/.cpp
      XboxOneModule.h/.cpp
```
