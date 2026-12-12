package eventos;

import java.util.List;
import java.util.ArrayList;

import alteraciones.Alteracion;
import arena.Criatura;
import arena.Entrenador;
import movimientos.Movimiento;

// Reparte cada evento entre todos los observadores suscritos
public class Notificador implements ObservadorCombate {

  private final List<ObservadorCombate> observadores = new ArrayList<>();

  public void suscribir (ObservadorCombate o) { observadores.add(o); }

  public void desuscribir (ObservadorCombate o) { observadores.remove(o); }

  @Override
  public void criaturaEnviada (Entrenador e, Criatura c) {
    for (ObservadorCombate o : observadores) o.criaturaEnviada(e, c);
  }

  @Override
  public void criaturaCambiada (Entrenador e, Criatura retirada, Criatura enviada) {
    for (ObservadorCombate o : observadores) o.criaturaCambiada(e, retirada, enviada);
  }

  @Override
  public void inicioTurno (int turno, Entrenador e) {
    for (ObservadorCombate o : observadores) o.inicioTurno(turno, e);
  }

  @Override
  public void pocionUsada (Entrenador e, Criatura c) {
    for (ObservadorCombate o : observadores) o.pocionUsada(e, c);
  }

  @Override
  public void movimientoUsado (Criatura c, Movimiento m) {
    for (ObservadorCombate o : observadores) o.movimientoUsado(c, m);
  }

  @Override
  public void danhoRecibido (Criatura c, int danho) {
    for (ObservadorCombate o : observadores) o.danhoRecibido(c, danho);
  }

  @Override
  public void curacion (Criatura c, int recuperados) {
    for (ObservadorCombate o : observadores) o.curacion(c, recuperados);
  }

  @Override
  public void alteracionAplicada (Criatura c, Alteracion a) {
    for (ObservadorCombate o : observadores) o.alteracionAplicada(c, a);
  }

  @Override
  public void alteracionSinEfecto (Criatura c, Alteracion actual) {
    for (ObservadorCombate o : observadores) o.alteracionSinEfecto(c, actual);
  }

  @Override
  public void noPuedeActuar (Criatura c, Alteracion a) {
    for (ObservadorCombate o : observadores) o.noPuedeActuar(c, a);
  }

  @Override
  public void danhoPorAlteracion (Criatura c, Alteracion a, int danho) {
    for (ObservadorCombate o : observadores) o.danhoPorAlteracion(c, a, danho);
  }

  @Override
  public void alteracionTerminada (Criatura c, Alteracion a) {
    for (ObservadorCombate o : observadores) o.alteracionTerminada(c, a);
  }

  @Override
  public void criaturaDebilitada (Criatura c) {
    for (ObservadorCombate o : observadores) o.criaturaDebilitada(c);
  }

  @Override
  public void finCombate (Entrenador ganador, int turnos) {
    for (ObservadorCombate o : observadores) o.finCombate(ganador, turnos);
  }
}
