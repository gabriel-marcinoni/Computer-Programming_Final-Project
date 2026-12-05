COMO COMPILAR E EXECUTAR O CÓDIGO

1. Verificar se o compilador gcc está instalado na máquina, escrevendo no terminal:
    gcc --version

2. Caso o gcc esteja instalado, pule para a etapa 3. Senão, instale o gcc na sua máquina:

    No Windows x86_64:
        Acessar: https://github.com/niXman/mingw-builds-binaries/releases
        Selecione a versão mais recente do mingw
        Faça o download de x86_64-[versao mais recente]-release-posix-seh-ucrt-rt_v14-rev1.7z 
        Descompacte a pasta do download, copie e cole a pasta no disco c:
        Aperte a tecla Windows, pesquise por "Variáveis de ambiente", pressione Enter e, na janela que abrir, aperte o botão "Variáveis de Ambiente"
        Na variável "PATH", clique em "Editar", e adicione o caminho c:\mingw64\bin 
        Abrir e fechar o terminal do powershell
        Executar no terminal do powershell:
        gcc --version (obs: pra confirmar que está instalada a versão mais recente)

    No Ubuntu:
        Executar no terminal bash:
        sudo apt update
        sudo apt install build-essential
        gcc --version (obs: pra confirmar que está instalado)

3. Procure o caminho em que a pasta "PC1_projeto-final" está salva.
    Exemplo: C:\Users\usuario\Downloads\PC1_projeto-final

4. Verifique se essa é a organização do projeto:
    include\
        arquivo.h
        livro.h
        utils.h
        vetor.h
    src\
        arquivo.c
        livro.c
        main.c
        utils.c
        vetor.c
    livros.dat
    livros.txt
    makefile

5. No terminal, ir até o caminho da pasta:
    Exemplo: C:\Users\usuario\Downloads\PC1_projeto-final
    cd Users
    cd usuario
    cd Downloads
    cd PC1_projeto-final

6. Compilar o código no caminho da pasta:

    No powershell: 
    mingw32-make

    No bash:
    make

7. Executar o código:

    No powershell:
    .\projetofinal_gerenciamento-livros

    No bash:
    ./projetofinal_gerenciamento-livros

8. Depois que encerrar o programa, você poderá limpar os arquivos objetos ou dependentes e o executável:

    No powershell: 
    mingw32-make clean

    No bash:
    make clean