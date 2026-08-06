import cv2
import numpy as np
import serial
import math
import time

URL_CAMARA = "http://196.91.51.208:8080/video"

try:
    puerto_serial = serial.Serial('COM7', 115200, timeout=1) 
    print("Puerto serial abierto con éxito.")
except Exception as e:
    print(f"Error abriendo el puerto serial: {e}")
    puerto_serial = None 

def main():
    print("Conectando a la cámara del celular...") 
    cap = cv2.VideoCapture(URL_CAMARA) 
    
    cap.set(cv2.CAP_PROP_BUFFERSIZE, 1) 

    if not cap.isOpened(): 
        print("Error: No se pudo conectar a la cámara. Revisa la IP y el WiFi.") 
        return 

    # --- Lectura del angulo por ARUCO ---
    try:
        diccionario = cv2.aruco.getPredefinedDictionary(cv2.aruco.DICT_4X4_50)
        parametros = cv2.aruco.DetectorParameters()
        detector = cv2.aruco.ArucoDetector(diccionario, parametros)
    except AttributeError:
        # Respaldo por version de python 4.17
        diccionario = cv2.aruco.Dictionary_get(cv2.aruco.DICT_4X4_50)
        parametros = cv2.aruco.DetectorParameters_create()

    # --- Variables de Filtro  y Control ---
    alpha = 0.15 
    angulo_filtrado = 0.0 
    primera_lectura = True 
    angulo_real = None 
    error = 0.0 

    while True: 
        ret, frame = cap.read() 
        if not ret:
            print("Error leyendo el fotograma.") 
            break 

        # --- Conversión a escala de grises
        gray = cv2.cvtColor(frame, cv2.COLOR_BGR2GRAY)

        # --- Detección de marcadores
        try:
            esquinas, ids, rechazados = detector.detectMarkers(gray)
        except NameError:
            esquinas, ids, rechazados = cv2.aruco.detectMarkers(gray, diccionario, parameters=parametros)

        # Procesamiento solo si se ven los 2 marcadores
        if ids is not None and len(esquinas) == 2:
            cv2.aruco.drawDetectedMarkers(frame, esquinas, ids)
            
            centros = []
            
            # --- Calcular el centroide de cada marcador ---
            for esquinas_marcador in esquinas:
                puntos = esquinas_marcador[0]
                cx = sum(p[0] for p in puntos) / 4.0
                cy = sum(p[1] for p in puntos) / 4.0
                centros.append((cx, cy))
                
                cv2.circle(frame, (int(cx), int(cy)), 5, (0, 0, 255), -1)

            centros.sort(key=lambda c: c[0])
            centro_izq = centros[0]
            centro_der = centros[1]
            
            # --- Dibujar la línea del eje ---
            cv2.line(frame, (int(centro_izq[0]), int(centro_izq[1])), 
                            (int(centro_der[0]), int(centro_der[1])), (0, 255, 0), 2)

            # --- Calcular el ángulo de inclinación ---
            delta_x = centro_der[0] - centro_izq[0]
            delta_y = centro_der[1] - centro_izq[1]
            
            angulo_rad = math.atan2(delta_y, delta_x)
            angulo_corregido = math.degrees(angulo_rad)

            # --- Filtro pasa-bajas exponencial ---
            if primera_lectura: 
                angulo_filtrado = angulo_corregido
                primera_lectura = False 
            else: 
                angulo_filtrado = (alpha * angulo_corregido) + ((1.0 - alpha) * angulo_filtrado) 
            
            # --- Lógica de transmisión ---
            if puerto_serial is not None and puerto_serial.is_open: 
                # --- Envío del setpoint a la ESP
                trama = f"<{angulo_filtrado:.2f}>\n" 
                puerto_serial.write(trama.encode('utf-8')) 
                
                while puerto_serial.in_waiting > 0: 
                    try: 
                        respuesta = puerto_serial.readline().decode('utf-8', errors='ignore').strip()
                        
                        if respuesta.startswith("R:"): 
                            angulo_real = float(respuesta.split(":")[1])
                            
                            # --- Calculo de error ---
                            error = angulo_filtrado - angulo_real 
                        elif respuesta: 
                            print(f"[ESP32 Debug] {respuesta}") 
                    except Exception as e: 
                        print(f"Error parseando UART: {e} | Dato crudo: {respuesta}") 

        # --- Impresión en terminal ---
        if angulo_real is not None: 
            print(f"Ref (Cam): {angulo_filtrado:>6.2f}° | Real (Planta): {angulo_real:>6.2f}° | Error: {error:>6.2f}°") 
        else: 
            print(f"Ref (Cam): {angulo_filtrado:>6.2f}° | Real (Planta): Esperando datos... | Error: Esperando...") 
            
        # --- Mostrar cámara ---
        cv2.imshow("Vision - Control ArUco", frame)

        if cv2.waitKey(1) & 0xFF == ord('q'): 
            break

    cap.release() 
    cv2.destroyAllWindows()
    
    # --- Modo Seguro ---
    if puerto_serial is not None and puerto_serial.is_open: 
        print("Activando modo seguro: Regresando balancín a 0.00°...") 
        trama_segura = "<0.00>\n" 
        puerto_serial.write(trama_segura.encode('utf-8'))
        
        # --- Retardo para porder leer el Buffer ---
        time.sleep(0.1)  
        
        puerto_serial.close()
        print("Puerto cerrado correctamente.") 

if __name__ == '__main__': 
    main() 