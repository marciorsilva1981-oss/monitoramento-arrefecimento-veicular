# Sistema de Monitoramento de Arrefecimento Veicular

Este projeto foi desenvolvido como Trabalho de Conclusão de Curso (TCC) na **Fatec Santo André**, para a graduação em Eletrônica Automotiva.

## 📋 Descrição
O sistema monitora em tempo real a temperatura e a pressão do líquido de arrefecimento de um motor a combustão, enviando alertas preventivos em caso de anomalias térmicas.

## 🛠️ Tecnologias Utilizadas
* **Microcontrolador:** Arduino Uno (Atmega328P)
* **Linguagem:** C / C++ (Arduino IDE)
* **Sensores:** Sensor de temperatura NTC, Sensor de Pressão Analógico e um potenciômetro de 1K para realiza a simulação do líquido de arrefecimento.
* **Interface:** Display Oled 0.96" I2C para exibição de dados.

## 📐 Metodologia
O projeto envolveu a calibração dos sensores através de tabelas de correlação tensão/temperatura e a implementação de lógica de histerese para evitar falsos alertas de superaquecimento.

## 📸 Fotos do Projeto
![Prototipo montado](https://github.com/user-attachments/assets/f1fbfa47-1092-444b-b90c-3b97b154cb06)
<img width="390" height="459" alt="Diagrama resistores em série com os LEDs" src="https://github.com/user-attachments/assets/1450f699-cd32-493a-a0a6-42d09bb68a92" />
![Diagrama elétrico](https://github.com/user-attachments/assets/bb935a47-9486-4efa-8acb-04330f18ecec)


