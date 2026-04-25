# Mini-Libc

Mini-Libc este o implementare minimală a bibliotecii standard C pentru sisteme Linux (x86_64). Proiectul a fost dezvoltat pentru a înlocui biblioteca sistemului (glibc) și interacționează direct cu kernel-ul de Linux folosind apeluri de sistem  la un nivel extrem de apropiat de hardware.

Scopul acestui proiect este demonstrarea unei înțelegeri profunde a modului în care funcționează sistemele de operare : trecerea de la User Space la Kernel Space, managementul memoriei virtuale și manipularea descriptorilor de fișiere (POSIX I/O).

## Funcționalități Implementate

Proiectul acoperă implementarea manuală a următoarelor module și headere din standardul C:

### 1. Manipularea Șirurilor și a Memoriei (<string.h>)

Funcții optimizate pentru lucrul cu string-uri și adrese de memorie:

* String-uri: strcpy(), strncpy(), strcat(), strncat(), strlen(), strcmp(), strncmp(), strstr(), strrstr().

* Memorie: memcpy(), memset(), memmove(), memcmp().

### 2. Managementul Dinamic al Memoriei (<stdlib.h>, <sys/mman.h>)
   
Alocatorul de memorie folosește o structură internă de tip listă înlănțuită pentru a ține evidența blocurilor alocate/eliberate și utilizează apelurile de sistem mmap / munmap pentru a cere pagini de memorie direct de la kernel.

* Funcții: malloc(), calloc(), realloc(), realloc_array(), free().

* Syscall Wrappers: mmap(), mremap(), munmap().

### 3. POSIX File I/O (<unistd.h>, <sys/fcntl.h>, <sys/stat.h>)

Wrapper-e pentru funcțiile de bază de interacțiune cu sistemul de fișiere:

* File Control: open(), close().

* Manipulare & Meta-date: lseek(), stat(), fstat(), truncate(), ftruncate().

### 4. Funcții Utilitare Adiționale (<stdio.h>, <time.h>)

* I/O Standard: puts().

* Time Management: sleep(), nanosleep().

### 5. Error Handling (<errno.h>)

Implementarea variabilei globale errno. Toate funcțiile care efectuează apeluri de sistem setează corect variabila errno în caz de eșec (ex: permisiuni invalide, fișier inexistent), mimând perfect comportamentul din glibc.

🛠️## Arhitectură și Detalii Tehnice

* Syscall Interface: Deoarece proiectul nu folosește biblioteci externe, invocarea apelurilor de sistem se face prin intermediul funcției interne syscall(), care execută direct instrucțiunea de asamblare specifică arhitecturii x86_64 pentru a întrerupe execuția procesorului și a pasa controlul kernel-ului.

* Freestanding Environment: Codul sursă este compilat folosind flag-uri specifice pentru a evita linkarea implicită a funcțiilor sistem (ex: -nostdlib, -fno-builtin).

##  Instrucțiuni de Compilare și Testare

Proiectul este împărțit în libc/ (codul sursă al bibliotecii), samples/ (exemple de utilizare) și tests/ (checker-ul automat).

 Compilarea bibliotecii (Mini-Libc):
cd libc/
make

 Compilarea programelor de test/sample:
cd samples/
make



Rularea suitei de teste (Checker):

cd tests/
make check
