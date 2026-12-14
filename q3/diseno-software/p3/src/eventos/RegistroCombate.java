package eventos;

import alteraciones.Alteracion;
import arena.Criatura;
import arena.Entrenador;
import movimientos.Movimiento;

public class RegistroCombate extends ObservadorConsola {

  private static String vida (Criatura c) {
    return " [" + c.getPv() + "/" + c.getPvMaximos() + " PV]";
  }

  @Override
  public void criaturaEnviada (Entrenador e, Criatura c) {
    escribir(e.getNombre() + " envía a " + c.getNombre() + ".");
  }

  @Override
  public void criaturaCambiada (Entrenador e, Criatura retirada, Criatura enviada) {
    escribir(e.getNombre() + " retira a " + retirada.getNombre()
      + " y envía a " + enviada.getNombre() + ".");
  }

  @Override
  public void inicioTurno (int turno, Entrenador e) {
    escribir("--- Turno " + turno + " (" + e.getNombre() + ") ---");
  }

  @Override
  public void pocionUsada (Entrenador e, Criatura c) {
    escribir(e.getNombre() + " usa una poción en " + c.getNombre()
      + " (quedan " + e.getPociones() + ").");
  }

  @Override
  public void movimientoUsado (Criatura c, Movimiento m) {
    escribir(c.getNombre() + " usa " + m.getNombre() + ".");
  }

  @Override
  public void danhoRecibido (Criatura c, int danho) {
    escribir(c.getNombre() + " recibe " + danho + " puntos de daño." + vida(c));
  }

  @Override
  public void curacion (Criatura c, int recuperados) {
    escribir(c.getNombre() + " recupera " + recuperados + " PV." + vida(c));
  }

  @Override
  public void alteracionAplicada (Criatura c, Alteracion a) {
    escribir(c.getNombre() + " ahora está " + a.getNombre() + ".");
  }

  @Override
  public void alteracionSinEfecto (Criatura c, Alteracion actual) {
    escribir("No tiene efecto: " + c.getNombre() + " ya está " + actual.getNombre() + ".");
  }

  @Override
  public void noPuedeActuar (Criatura c, Alteracion a) {
    escribir(c.getNombre() + " está " + a.getNombre() + " y no puede actuar.");
  }

  @Override
  public void danhoPorAlteracion (Criatura c, Alteracion a, int danho) {
    escribir(c.getNombre() + " está " + a.getNombre() + " y sufre "
      + danho + " puntos de daño." + vida(c));
  }

  @Override
  public void alteracionTerminada (Criatura c, Alteracion a) {
    escribir(c.getNombre() + " ya no está " + a.getNombre() + ".");
  }

  @Override
  public void criaturaDebilitada (Criatura c) {
    escribir("¡" + c.getNombre() + " se ha debilitado!");
  }

  @Override
  public void finCombate (Entrenador ganador, int turnos) {
    escribir("¡" + ganador.getNombre() + " gana el combate en " + turnos + " turnos!");
  }
}
