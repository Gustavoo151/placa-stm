/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Definições para os LEDs */
#define LED_GREEN_PORT      GPIOB
#define LED_GREEN_PIN       GPIO_PIN_0
#define LED_BLUE_PORT       GPIOB
#define LED_BLUE_PIN        GPIO_PIN_7
#define LED_RED_PORT        GPIOB
#define LED_RED_PIN         GPIO_PIN_14

/* Definições para PWM */
#define PWM_FREQUENCY_HZ    100  // Frequência do PWM em Hz

/* Protótipos de funções */
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
void software_pwm_multi(uint16_t frequency, uint8_t duty_cycle_red, uint8_t duty_cycle_green, uint8_t duty_cycle_blue);
void software_pwm_led(GPIO_TypeDef* port, uint16_t pin, uint16_t frequency, uint8_t duty_cycle);

/**
  * @brief  Função principal
  * @retval int
  */
int main(void)
{
  /* Inicialização do MCU */
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();

  /* Valores dos duty cycles para cada LED */
  uint8_t duty_red = 25;    // 25%
  uint8_t duty_green = 50;  // 50%
  uint8_t duty_blue = 75;   // 75%

  /* Loop infinito */
  while (1)
  {
    /* Método 1: Controle sequencial dos LEDs */
    software_pwm_multi(PWM_FREQUENCY_HZ, duty_red, duty_green, duty_blue);
    
    /* Método alternativo: você poderia usar este código para controlar os LEDs
       de forma independente, mas isso exigiria implementação com timers para
       obter verdadeiro PWM paralelo */
    /*
    software_pwm_led(LED_RED_PORT, LED_RED_PIN, PWM_FREQUENCY_HZ, duty_red);
    software_pwm_led(LED_GREEN_PORT, LED_GREEN_PIN, PWM_FREQUENCY_HZ, duty_green);
    software_pwm_led(LED_BLUE_PORT, LED_BLUE_PIN, PWM_FREQUENCY_HZ, duty_blue);
    */
  }
}

/**
  * @brief  Gera PWM por software para um único LED
  * @param  port: Porta GPIO do LED
  * @param  pin: Pino GPIO do LED
  * @param  frequency: Frequência do PWM em Hz
  * @param  duty_cycle: Duty cycle em porcentagem (0-100)
  * @retval None
  */
void software_pwm_led(GPIO_TypeDef* port, uint16_t pin, uint16_t frequency, uint8_t duty_cycle)
{
  // Limita o duty cycle entre 0 e 100
  if (duty_cycle > 100) duty_cycle = 100;
  
  // Calcula período em ms
  uint32_t period_ms = 1000 / frequency;
  
  // Calcula os tempos ON e OFF com base no duty cycle
  uint32_t on_time = (period_ms * duty_cycle) / 100;
  uint32_t off_time = period_ms - on_time;
  
  // Liga GPIO durante tempo ON (somente se duty cycle > 0)
  if (on_time > 0) {
    HAL_GPIO_WritePin(port, pin, GPIO_PIN_SET);
    HAL_Delay(on_time);
  }
  
  // Desliga GPIO durante tempo OFF (somente se duty cycle < 100)
  if (off_time > 0) {
    HAL_GPIO_WritePin(port, pin, GPIO_PIN_RESET);
    HAL_Delay(off_time);
  }
}

/**
  * @brief  Gera PWM por software para os três LEDs em sequência
  * @param  frequency: Frequência do PWM em Hz
  * @param  duty_cycle_red: Duty cycle do LED vermelho (0-100)
  * @param  duty_cycle_green: Duty cycle do LED verde (0-100)
  * @param  duty_cycle_blue: Duty cycle do LED azul (0-100)
  * @retval None
  */
void software_pwm_multi(uint16_t frequency, uint8_t duty_cycle_red, uint8_t duty_cycle_green, uint8_t duty_cycle_blue)
{
  // Cálculos para determinar a duração de um ciclo completo
  uint32_t total_period_ms = 1000 / frequency;
  uint32_t step_time_ms = 1; // Resolução temporal mínima em ms
  
  // Total de steps para completar um ciclo
  uint32_t total_steps = total_period_ms / step_time_ms;
  
  // Calcula a quantidade de steps para cada LED estar ligado
  uint32_t red_on_steps = (total_steps * duty_cycle_red) / 100;
  uint32_t green_on_steps = (total_steps * duty_cycle_green) / 100;
  uint32_t blue_on_steps = (total_steps * duty_cycle_blue) / 100;
  
  // Executa o ciclo do PWM
  for (uint32_t step = 0; step < total_steps; step++) {
    // Determina o estado de cada LED com base no step atual
    HAL_GPIO_WritePin(LED_RED_PORT, LED_RED_PIN, (step < red_on_steps) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED_GREEN_PORT, LED_GREEN_PIN, (step < green_on_steps) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED_BLUE_PORT, LED_BLUE_PIN, (step < blue_on_steps) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    
    // Espera pelo tempo de step
    HAL_Delay(step_time_ms);
  }
}

/**
  * @brief Inicialização do Sistema de Clock
  * @retval None
  */
void SystemClock_Config(void)
{
  // Configuração do clock omitida para brevidade
  // Esta função deve ser configurada de acordo com as necessidades do sistema
}

/**
  * @brief Inicialização dos GPIOs
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* Habilita o clock para as portas GPIO */
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /* Configuração dos pinos dos LEDs como saída */
  GPIO_InitStruct.Pin = LED_RED_PIN | LED_GREEN_PIN | LED_BLUE_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* Inicializa os LEDs como desligados */
  HAL_GPIO_WritePin(LED_RED_PORT, LED_RED_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(LED_GREEN_PORT, LED_GREEN_PIN, GPIO_PIN_RESET);
  HAL_GPIO_WritePin(LED_BLUE_PORT, LED_BLUE_PIN, GPIO_PIN_RESET);
}