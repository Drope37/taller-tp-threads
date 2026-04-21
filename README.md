# Argentum Online - PoC Threads

## Descripción
Implementación de un sistema cliente-servidor multithreading para el juego Argentum Online
El servidor mantiene una partida con 4 NPCs (Orc, Wolf, Dragon, Skeleton) y acepta múltiples
clientes que pueden derrotarlos. Cuando un NPC es derrotado reaparece luego de unos segundos
Cada evento se transmite a todos los clientes conectados mediante broadcast

## Compilación
```
make -f MakefileThreads
```

## Ejecución
Servidor:
```
./server <puerto>
```

Cliente:
```
./client <hostname> <puerto>
```

El servidor finaliza al recibir `q` por entrada estándar.

## Créditos
La clase `Socket` fue tomada del repositorio de la cátedra:
https://github.com/eldipa/sockets-en-cpp
