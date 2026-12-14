package arena;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;

import alteraciones.Alteracion;
import alteraciones.SinAlteracion;
import eventos.ObservadorCombate;
import movimientos.Movimiento;

public class Criatura {

  private final String nombre;
  private final int pvMaximos;
  private final int ataque;
  private final int defensa;
  private final List<Movimiento> movimientos;
  private int pv;
  private Alteracion alteracion = SinAlteracion.getInstancia();

  public Criatura (String nombre, int pvMaximos, int ataque, int defensa,
                   Movimiento primero, Movimiento segundo) {
    if (pvMaximos <= 0 || ataque <= 0 || defensa <= 0)
      throw new IllegalArgumentException("Los PV, el ataque y la defensa deben ser positivos");
    this.nombre = nombre;
    this.pvMaximos = pvMaximos;
    this.ataque = ataque;
    this.defensa = defensa;
    this.movimientos = new ArrayList<>();
    this.movimientos.add(primero);
    this.movimientos.add(segundo);
    this.pv = pvMaximos;
  }

  public void recibirDanho (int danho) {
    if (danho < 0) throw new IllegalArgumentException("El daño no puede ser negativo");
    pv = Math.max(0, pv - danho);
  }

  // Devuelve los PV que ha recuperado realmente
  public int curar (int cantidad) {
    if (cantidad < 0) throw new IllegalArgumentException("La curación no puede ser negativa");
    if (estaDebilitada()) return 0;
    int antes = pv;
    pv = Math.min(pvMaximos, pv + cantidad);
    return pv - antes;
  }

  public boolean estaDebilitada () { return pv == 0; }

  public boolean tienePvPorDebajoDe (int porcentaje) {
    return pv * 100 < pvMaximos * porcentaje;
  }

  public boolean alterar (Alteracion nueva) {
    if (tieneAlteracion()) return false;
    this.alteracion = nueva;
    return true;
  }

  public void quitarAlteracion () {
    this.alteracion = SinAlteracion.getInstancia();
  }

  public boolean puedeUsarMovimientos () {
    return !estaDebilitada() && alteracion.permiteMovimiento();
  }

  public void finDeTurno (ObservadorCombate obs) {
    if (!estaDebilitada()) alteracion.alFinalDelTurno(this, obs);
  }

  public boolean tieneAlteracion () { return alteracion.esAlteracion(); }

  // Si empatan se queda con el primero
  public Movimiento getMovimientoMasDanhino (Criatura rival) {
    Movimiento mejor = movimientos.getFirst();
    for (Movimiento m : movimientos) {
      if (m.calcularDanho(this, rival) > mejor.calcularDanho(this, rival)) mejor = m;
    }
    return mejor;
  }

  // Getters
  public String getNombre () { return this.nombre; }
  public int getPvMaximos () { return this.pvMaximos; }
  public int getAtaque () { return this.ataque; }
  public int getDefensa () { return this.defensa; }
  public int getPv () { return this.pv; }
  public Alteracion getAlteracion () { return this.alteracion; }
  public List<Movimiento> getMovimientos () { return Collections.unmodifiableList(movimientos); }
}
