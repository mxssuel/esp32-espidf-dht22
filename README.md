# ESP32 - ESP-IDF - Leitor de Temperatura e Umidade do Ar

Leitura de temperatura e umidade do ar usando ESP32 e o sensor DHT22 em um projeto ESP-IDF com a linguagem C.

## Configuração

Com o ESP-IDF devidamente instalado e configurado, chame:

```sh
idf.py menuconfig
```

Ao fazer isso, todas as dependências do projeto serão baixadas e você também poderá configurar coisas relativas ao seu ESP32, como memória e etc.

## Execução

Se for a primeira execução, compile e já veja a saída no monitor:

```sh
idf.py build flash monitor
```

Caso já tenha feito o flash antes, para usar, basta chamar:

```sh
idf.py monitor
```
