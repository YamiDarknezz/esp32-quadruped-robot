# 🖨️ Modelos 3D - Robot Cuadrúpedo

Archivos STL para imprimir todas las piezas del robot cuadrúpedo.

## 📋 Lista de Piezas

### Cuerpo Principal

| Pieza           | Archivo      | Cantidad | Tiempo aprox. | Vista                          |
| --------------- | ------------ | -------- | ------------- | ------------------------------ |
| Cuerpo Superior | `body_u.stl` | 1        | 3-4 horas     | ![](../docs/images/body_u.png) |
| Cuerpo Inferior | `body_d.stl` | 1        | 3-4 horas     | ![](../docs/images/body_d.png) |

### Componentes de las Patas (x4)

| Pieza           | Archivo       | Cantidad | Tiempo aprox. | Vista                           |
| --------------- | ------------- | -------- | ------------- | ------------------------------- |
| Coxa Izquierda  | `coxa_l.stl`  | 4        | 1 hora c/u    | ![](../docs/images/coxa_l.png)  |
| Coxa Derecha    | `coxa_r.stl`  | 4        | 1 hora c/u    | ![](../docs/images/coxa_r.png)  |
| Fémur           | `femur_1.stl` | 4        | 1.5 horas c/u | ![](../docs/images/femur_1.png) |
| Tibia Izquierda | `tibia_l.stl` | 4        | 45 min c/u    | ![](../docs/images/tibia_l.png) |
| Tibia Derecha   | `tibia_r.stl` | 4        | 45 min c/u    | ![](../docs/images/tibia_r.png) |

### Soportes

| Pieza         | Archivo      | Cantidad | Tiempo aprox. | Vista                          |
| ------------- | ------------ | -------- | ------------- | ------------------------------ |
| Soporte Servo | `s_hold.stl` | 12       | 20 min c/u    | ![](../docs/images/s_hold.png) |

## ⏱️ Resumen de Impresión

- **Tiempo total estimado:** 15-20 horas
- **Filamento requerido:** ~250g PLA
- **Número total de piezas:** 27 piezas

## 🔧 Configuración de Impresión Recomendada

### Parámetros Básicos

```
Material: PLA
Altura de capa: 0.2mm
Relleno: 20-30%
Velocidad: 50-60 mm/s
Temperatura extrusor: 200-210°C
Temperatura cama: 60°C
```

### Parámetros Avanzados

| Parámetro                  | Valor Recomendado     | Notas                |
| -------------------------- | --------------------- | -------------------- |
| **Perímetros/Paredes**     | 3-4 líneas            | Mayor resistencia    |
| **Capa superior/inferior** | 4-5 capas             | Mejor acabado        |
| **Soportes**               | Opcional              | Solo si es necesario |
| **Adherencia**             | Brim o Raft           | Para piezas grandes  |
| **Ventilador**             | 100% (después capa 2) | Para mejor calidad   |

## 📐 Orientación de Impresión

### Recomendaciones

**Cuerpos (Superior/Inferior):**

- Orientación: Cara plana hacia abajo
- Soportes: No necesarios
- Brim: Recomendado

**Coxa (Izquierda/Derecha):**

- Orientación: Parte plana hacia abajo
- Soportes: No necesarios

**Fémur:**

- Orientación: Horizontal, cara plana hacia abajo
- Soportes: Puede necesitar en articulaciones

**Tibia (Izquierda/Derecha):**

- Orientación: Vertical, base hacia abajo
- Soportes: No necesarios

**Soporte Servo:**

- Orientación: Base plana hacia abajo
- Soportes: No necesarios

## 🎨 Post-Procesado

### Limpieza

1. **Retirar soportes** (si se usaron)
2. **Lijar bordes ásperos** con lija 220
3. **Limpiar agujeros** con broca de tamaño apropiado
4. **Verificar ensamble** de servos antes de pegar

### Acabado (Opcional)

- **Pintura:** Imprimación + pintura acrílica
- **Lijado:** Progresivo 220 → 400 → 600
- **Relleno:** Pasta Bondo para acabado suave

## 🔩 Ensamblaje

### Herramientas Necesarias

- Pegamento cianoacrilato (Loctite o similar)
- Destornilladores pequeños
- Tornillos servos (incluidos con SG90)
- Alicate de corte
- Lima pequeña

### Orden de Ensamblaje Recomendado

1. **Montar servos en soportes**

   - Usar tornillos incluidos con servos
   - No apretar demasiado

2. **Ensamblar patas individualmente**

   - Coxa → Fémur → Tibia
   - Verificar movimiento libre

3. **Montar patas en cuerpo**

   - Verificar orientación (L/R)
   - Pegar cuando estés seguro

4. **Calibrar antes de pegar permanentemente**
   - Usar `firmware/test/servo-test.ino`
   - Verificar posición a 90°

### Video Tutorial

Sigue el tutorial de ensamblaje completo (adaptado a ESP32):

[![Tutorial](https://img.youtube.com/vi/vDSJxl-McLs/0.jpg)](https://youtu.be/vDSJxl-McLs)

**Créditos:** [@MuyfacildeHacer](https://www.youtube.com/@MuyfacildeHacer)

## ⚠️ Notas Importantes

### Tolerancias

- Los agujeros para servos pueden necesitar **limarse ligeramente**
- Si están muy apretados, NO fuerces. Usa lima circular
- Si están muy flojos, usa cinta adhesiva o pegamento

### Piezas Críticas

**Coxas (L/R):** Asegúrate de imprimir las correctas para cada lado

**Tibias (L/R):** Deben ser espejo entre sí

**Soportes Servo:** Imprimir 12 piezas (3 por pata)

### Antes de Pegar

✅ Verifica que TODOS los servos funcionen  
✅ Prueba el ensamble sin pegamento  
✅ Calibra con el test (`servo-test.ino`)  
✅ Toma fotos de referencia

## 🔄 Modificaciones

### Cambios Comunes

**Aumentar resistencia:**

- Relleno 40-50%
- 4-5 perímetros
- Material: PETG o ABS

**Reducir tiempo:**

- Altura de capa 0.3mm
- Relleno 15%
- Menos perímetros (mínimo 3)

**Mejorar estética:**

- Altura de capa 0.1mm
- Relleno 20%
- Post-procesado con lijado

## 📏 Dimensiones de Referencia

### Verificación de Escala

Si tus piezas salen de tamaño incorrecto, verifica:

- **Escala en slicer:** Debe ser 100%
- **Firmware de impresora:** Pasos/mm calibrados
- **Flow rate:** 100% (ajustar si es necesario)

### Medidas Aproximadas

| Pieza           | Largo | Ancho | Alto |
| --------------- | ----- | ----- | ---- |
| Cuerpo Superior | 90mm  | 70mm  | 15mm |
| Cuerpo Inferior | 90mm  | 70mm  | 10mm |
| Coxa            | 40mm  | 25mm  | 15mm |
| Fémur           | 65mm  | 20mm  | 8mm  |
| Tibia           | 75mm  | 15mm  | 8mm  |

## 🔍 Control de Calidad

### Checklist Pre-Ensamblaje

- [ ] Todas las piezas impresas correctamente
- [ ] Sin warping o deformaciones
- [ ] Agujeros limpios y calibrados
- [ ] Servos encajan sin forzar
- [ ] Piezas L/R verificadas
- [ ] 12 soportes servo listos

### Checklist Post-Ensamblaje

- [ ] Patas se mueven libremente
- [ ] Servos montados firmes
- [ ] Sin roce entre piezas
- [ ] Cables organizados
- [ ] Robot balanceado
- [ ] Calibración a 90° correcta

## 💡 Tips y Trucos

### Optimización de Tiempo

**Impresión en lote:**

- Imprime múltiples piezas pequeñas juntas
- Agrupa por tiempo similar (todas las coxas juntas)
- Deja espacio entre piezas (5-10mm)

**Programación nocturna:**

- Impresiones largas (cuerpos) durante la noche
- Verifica primera capa antes de dormir
- Usa webcam para monitoreo remoto

### Ahorro de Filamento

- Usa relleno tipo "Gyroid" o "Grid" (más eficiente)
- Reduce perímetros en zonas no críticas
- Relleno variable: 15% general, 30% en zonas de stress

### Mejora de Calidad

- Calibra flow rate para cada filamento
- Usa "Z-hop" para evitar marcas
- Habilita "Coasting" para mejor acabado
- Retracción 6mm a 40mm/s (Bowden)

## 🔗 Recursos Adicionales

### Software Recomendado

**Slicers:**

- [Cura](https://ultimaker.com/software/ultimaker-cura) - Gratuito, fácil de usar
- [PrusaSlicer](https://www.prusa3d.com/page/prusaslicer_424/) - Gratuito, potente
- [Simplify3D](https://www.simplify3d.com/) - Pago, profesional

**Visualizadores 3D:**

- [Thingiverse Customizer](https://www.thingiverse.com/apps/customizer)
- [Microsoft 3D Builder](https://www.microsoft.com/en-us/p/3d-builder/9wzdncrfj3t6)
- [Blender](https://www.blender.org/) - Para modificaciones avanzadas

### Perfiles de Impresión

Descarga perfiles preconfigurados para diferentes impresoras:

```
📁 profiles/
  ├── cura_ender3.curaprofile
  ├── cura_prusa_mk3.curaprofile
  └── prusaslicer_generic.ini
```

_(Carpeta en desarrollo)_

## 🌍 Comunidad

### Comparte tu Build

¿Imprimiste el robot? ¡Comparte tu experiencia!

- 📸 Sube fotos de tu build
- 🎥 Graba videos del proceso
- 💬 Comparte tips en [Discussions](https://github.com/YamiDarknezz/esp32-quadruped-robot/discussions)
- ⭐ Etiqueta #ESP32QuadrupedRobot

### Modificaciones de la Comunidad

Si diseñaste mejoras o variaciones:

1. Fork el repositorio
2. Añade tus archivos STL modificados
3. Documenta los cambios
4. Envía un Pull Request

Ejemplos de mods populares:

- Compartimiento para batería
- Montaje mejorado para cámara
- Patas con sensores táctiles
- Diseño para servos más grandes

## 📊 Comparación de Materiales

| Material        | PLA        | PETG       | ABS         | TPU      |
| --------------- | ---------- | ---------- | ----------- | -------- |
| **Facilidad**   | ⭐⭐⭐⭐⭐ | ⭐⭐⭐⭐   | ⭐⭐⭐      | ⭐⭐     |
| **Resistencia** | ⭐⭐⭐     | ⭐⭐⭐⭐   | ⭐⭐⭐⭐    | ⭐⭐     |
| **Durabilidad** | ⭐⭐⭐     | ⭐⭐⭐⭐⭐ | ⭐⭐⭐⭐    | ⭐⭐⭐⭐ |
| **Precio**      | $          | $          | $           | $$       |
| **Recomendado** | ✅ Sí      | ✅ Sí      | ⚠️ Avanzado | ❌ No    |

**Recomendación:** PLA para principiantes, PETG para mayor durabilidad.

## 📝 Notas del Diseñador Original

> "Este diseño fue creado para ser impreso fácilmente sin soportes en la mayoría de las piezas.
> He optimizado las tolerancias para servos SG90 estándar. Si usas otros servos,
> puede que necesites ajustar los archivos."
>
> — **regishsu**, creador del diseño original

### Modificaciones en esta Versión

Este repositorio incluye los archivos STL originales de regishsu sin modificaciones.
Si necesitas versiones adaptadas para:

- Servos más grandes (MG996R, etc.)
- Diferentes configuraciones de patas
- Montajes personalizados

Considera usar [Thingiverse Customizer](https://www.thingiverse.com/thing:1009659)
o modificar en tu software CAD favorito.

## 🔐 Licencia de los Modelos

Estos modelos 3D están bajo **Licencia GNU GPL**, conforme al diseño original.

### Esto significa que puedes:

✅ Usar los modelos para uso personal  
✅ Modificar los diseños  
✅ Distribuir las modificaciones  
✅ Usar comercialmente (con condiciones)

### Debes:

📋 Mantener la misma licencia GPL  
📋 Dar crédito al autor original (regishsu)  
📋 Compartir las modificaciones bajo GPL  
📋 Incluir una copia de la licencia

Ver [LICENSE-3D-MODELS.txt](LICENSE.txt) para detalles completos.

## 📞 Soporte

### Problemas con Impresión

Si tienes problemas técnicos de impresión:

1. Consulta [All3DP Troubleshooting Guide](https://all3dp.com/1/common-3d-printing-problems-troubleshooting-3d-printer-issues/)
2. Pregunta en [r/3Dprinting](https://www.reddit.com/r/3Dprinting/)
3. Comunidad [Prusa Forum](https://forum.prusa3d.com/)

### Problemas con los Archivos

Si hay problemas con los STL:

- 🐛 [Reportar Issue](https://github.com/YamiDarknezz/esp32-quadruped-robot/issues)
- 💬 [Iniciar Discusión](https://github.com/YamiDarknezz/esp32-quadruped-robot/discussions)

## 🎓 Aprende Más

### Tutoriales Recomendados

- [Introducción a Impresión 3D](https://www.youtube.com/watch?v=nb-Bzf4nQdE) - All3DP
- [Cómo usar Cura](https://www.youtube.com/watch?v=eUNTlb5pph0) - CHEP
- [Calibración de Impresora](https://teachingtechyt.github.io/calibration.html) - Teaching Tech

### Proyectos Relacionados

- [Spot Mini Opendog](https://www.thingiverse.com/thing:3445283) - Robot cuadrúpedo más avanzado
- [Vorpal Hexapod](https://www.thingiverse.com/thing:2437959) - Robot de 6 patas
- [Robotic Arm](https://www.thingiverse.com/thing:1015238) - Brazo robótico impreso

## 🙏 Créditos

**Diseño 3D Original:**

- **Autor:** [regishsu](https://www.thingiverse.com/regishsu)
- **Proyecto:** [Spider robot (quad robot, quadruped)-SG90](https://www.thingiverse.com/thing:1009659)
- **Licencia:** GNU General Public License

**Adaptación ESP32:**

- **Autor:** Erick Plasencia
- **GitHub:** [@YamiDarknezz](https://github.com/YamiDarknezz)
- **Email:** erick.plasencia54@gmail.com

---

<div align="center">

**¿Listo para imprimir? ¡Suerte con tu build! 🖨️**

[⬆ Volver al README principal](../README.md)

</div>
