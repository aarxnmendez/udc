package eventos;

import alteraciones.Alteracion;
import arena.Criatura;
import arena.Entrenador;
import movimientos.Movimiento;

// Cada observador solo sobrescribe los eventos que le interesan
public interface ObservadorCombate {

  default void criaturaEnviada (Entrenador e, Criatura c) {}
  default void criaturaCambiada (Entrenador e, Criatura retirada, Criatura enviada) {}
  default void inicioTurno (int turno, Entrenador e) {}
  default void pocionUsada (Entrenador e, Criatura c) {}
  default void movimientoUsado (Criatura c, Movimiento m) {}
  default void danhoRecibido (Criatura c, int danho) {}
  default void curacion (Criatura c, int recuperados) {}
  default void alteracionAplicada (Criatura c, Alteracion a) {}
  default void alteracionSinEfecto (Criatura c, Alteracion actual) {}
  default void noPuedeActuar (Criatura c, Alteracion a) {}
  default void danhoPorAlteracion (Criatura c, Alteracion a, int danho) {}
  default void alteracionTerminada (Criatura c, Alteracion a) {}
  default void criaturaDebilitada (Criatura c) {}
  default void finCombate (Entrenador ganador, int turnos) {}
}
