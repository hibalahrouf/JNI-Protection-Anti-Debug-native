# NativeGuardApp — Android JNI & Native Security Lab

## Présentation

NativeGuardApp est une application Android développée en Java et C++ permettant d’illustrer l’utilisation de JNI et du NDK Android pour implémenter une couche défensive native.

Le projet combine :

- Android Java
- JNI
- C++
- NDK
- CMake
- contrôles anti-debug simples
- journalisation native Logcat

L’objectif du laboratoire est de montrer comment certaines vérifications de sécurité peuvent être déplacées dans une bibliothèque native afin de rendre leur analyse plus difficile que dans du code Java classique.

---

# Package de l’application

```java
com.example.nativeguardapp
```

---

# Fonctionnalités implémentées

## Fonctions JNI

L’application expose les méthodes natives suivantes :

```java
isEnvironmentSuspicious()
getNativeGreeting()
computeFactorial(int n)
```

---

## Contrôles natifs

La bibliothèque native implémente :

- vérification anti-debug via `/proc/self/status`
- inspection de `/proc/self/maps`
- recherche de signatures suspectes
- journalisation native dans Logcat

---

## Réaction de sécurité

### Environnement normal

L’application affiche :

- statut vert
- message JNI autorisé
- calcul factoriel autorisé

---

### Environnement suspect

L’application affiche :

- alerte rouge
- blocage des fonctions JNI sensibles
- désactivation logique du démonstrateur natif

---

# Architecture du projet

```text
app/src/main/java/com/example/nativeguardapp/
│
├── MainActivity.java
├── activity_main.xml
└── strings.xml

app/src/main/cpp/
│
├── native-lib.cpp
└── CMakeLists.txt
```

---

# Fichiers principaux

## MainActivity.java

Responsable de :

- chargement de la bibliothèque native
- appels JNI
- adaptation de l’interface selon l’état détecté

---

## activity_main.xml

Interface utilisateur contenant :

- statut de sécurité
- message JNI
- résultat du calcul factoriel

---

## native-lib.cpp

Contient :

- logique JNI
- contrôles défensifs natifs
- logs Android natifs
- calcul factoriel

---

## CMakeLists.txt

Configure :

- compilation native
- génération de `libnative-lib.so`
- liaison avec la bibliothèque Android Log

---

# Fonctions natives internes

La couche C++ utilise :

```cpp
checkTraceState()
scanLoadedMaps()
evaluateNativeSecurity()
```

---

# Technologies utilisées

- Java
- C++
- JNI
- Android NDK
- CMake
- LLDB
- Android Logcat

---

# Chargement de la bibliothèque native

```java
System.loadLibrary("native-lib")
```

Cette étape charge :

```text
libnative-lib.so
```

au démarrage de l’application.

---

# Contrôle anti-debug

## Vérification `/proc/self/status`

La bibliothèque native inspecte :

```text
/proc/self/status
```

pour vérifier l’état de traçage du processus.

---

# Inspection mémoire

## Analyse `/proc/self/maps`

Le code natif analyse :

```text
/proc/self/maps
```

afin de rechercher certaines signatures suspectes dans les bibliothèques chargées.

---

# Journalisation native

Tag Logcat utilisé :

```text
NATIVE_GUARD
```

---

# Compilation du projet

## Android Studio

Vérifier l’installation de :

- NDK
- CMake
- LLDB

Puis :

1. Sync Gradle
2. Build Project
3. Run Application

---

# Tests réalisés

---

## Test 1 — Exécution normale

L’application est lancée avec :

```text
Run App
```

### Résultat attendu

- environnement normal détecté
- statut vert
- JNI actif
- factoriel calculé

---

## Capture — Exécution normale

![Normal UI](./1.png)

---

## Logs normaux attendus

```text
Trace state checked
Loaded map scan result: clear
Native security status: normal
Greeting requested through JNI
Factorial request result
```

---

## Capture — Logcat normal

![Normal Logs](./2.png)

---

## Test 2 — Exécution en mode Debug

L’application est lancée avec :

```text
Debug App
```

### Résultat attendu

- environnement suspect détecté
- blocage logique des fonctions natives
- affichage rouge

---

## Capture — Exécution Debug

![Debug UI](./3.png)

---

## Logs debug attendus

```text
Native security status: suspicious
```

---

## Capture — Logcat debug

![Debug Logs](./4.png)

---

# Résultats obtenus

## Exécution normale

- état de sécurité valide
- JNI opérationnel
- communication Java ↔ C++ fonctionnelle

---

## Exécution debug

- détection de contexte suspect
- blocage des démonstrations natives
- logs de sécurité générés correctement

---

# Concepts étudiés

- JNI
- Android NDK
- Bibliothèques natives `.so`
- Communication Java ↔ C++
- Anti-debug bas niveau
- Inspection mémoire Linux/Android
- Journalisation native
- CMake

---


# Conclusion

NativeGuardApp démontre comment une application Android peut intégrer une couche défensive native grâce à JNI et au NDK.

Le projet montre :

- l’intégration d’une bibliothèque C++ ;
- l’utilisation de JNI ;
- l’inspection native du système ;
- la communication Java ↔ natif ;
- l’adaptation dynamique de l’interface selon l’état de sécurité détecté.

Ce laboratoire constitue une excellente introduction pratique au développement natif défensif sous Android.

---

# Auteur

**Hiba Lahrouf**
