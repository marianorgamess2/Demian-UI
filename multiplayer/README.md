# Demian Multiplayer

Proyecto independiente del mod Demian UI y de Render. Este directorio contiene únicamente el desarrollo del multijugador.

## Objetivo

Multijugador en tiempo real para Geometry Dash 2.2081 (Geode 5.11.2) y 2.2091 (Geode 6.1.0), con interoperabilidad entre ambas versiones.

## Plataformas objetivo

- iOS
- Android
- Windows / PC

Cada combinación de versión y plataforma tendrá su propio artefacto de compilación cuando el SDK y el toolchain lo permitan.

## Funciones previstas

- Salas públicas y privadas.
- Contraseña para salas privadas; las contraseñas se almacenarán como hashes en el servidor, nunca en texto plano.
- Crear sala, unirse mediante código, buscar salas públicas y expulsar/bloquear jugadores.
- Identidad de jugador, avatar y estado de conexión.
- Sincronización en tiempo real de estado de partida, progreso y eventos de jugador.
- Reconexión y manejo de desconexiones.
- Interfaz adaptable a móvil y PC, con navegación táctil y controles accesibles.
- Protocolo de red versionado y común para permitir que clientes 2.2081 y 2.2091 compartan sala.

## Diseño de compatibilidad cruzada

Los clientes específicos de cada versión traducirán las estructuras internas de Geometry Dash a un protocolo de red estable. El servidor no dependerá de las estructuras internas del juego ni asumirá que ambos clientes usan el mismo SDK. Se negociarán versión de protocolo, capacidades y datos de sala al conectar.

## Seguridad y límites

- Transporte cifrado (WSS/TLS).
- Validación de entradas y límites de frecuencia en servidor.
- Contraseñas nunca enviadas a otros participantes ni registradas en logs.
- El servidor coordina el estado compartido; no se confiará en datos arbitrarios del cliente.

## Estado

Especificación inicial. Todavía no es un mod compilable ni un servicio de matchmaking desplegado. La implementación debe avanzar por etapas: protocolo y servidor, cliente Geode por versión, interfaz, luego builds y pruebas cruzadas en dispositivos reales.

## Estructura prevista

- `client/2081/`: cliente Geode para GD 2.2081 / Geode 5.11.2.
- `client/2091/`: cliente Geode para GD 2.2091 / Geode 6.1.0.
- `server/`: servicio de salas y sincronización.
- `protocol/`: mensajes y negociación de capacidades.
- `ui/`: recursos y componentes compartidos de interfaz.
- `.github/workflows/`: compilaciones independientes por versión y plataforma.
