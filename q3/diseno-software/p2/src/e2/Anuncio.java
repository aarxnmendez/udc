package e2;

import java.util.ArrayList;
import java.util.Collections;
import java.util.List;
import java.util.Objects;

public class Anuncio implements Comparable<Anuncio> {

    private int numeroReferencia;
    private double precioBase;
    private List<Double> preciosGaraje = new ArrayList<>();
    private int numeroHabitaciones;
    private double metrosCuadrados;
    private String codigoPostal;

    public int getNumeroReferencia() {
        return numeroReferencia;
    }
    public double getPrecioBase() {
        return precioBase;
    }
    public List<Double> getPreciosGaraje() {
        return Collections.unmodifiableList(preciosGaraje);
    }
    public int getNumeroHabitaciones() {
        return numeroHabitaciones;
    }
    public int getNumeroPlazasGaraje() {
        return preciosGaraje.size();
    }
    public double getMetrosCuadrados() {
        return metrosCuadrados;
    }
    public String getCodigoPostal() {
        return codigoPostal;
    }

    public void setPreciosGaraje(List<Double> preciosGaraje) {
        this.preciosGaraje = new ArrayList<>(preciosGaraje);
    }
    public void setPrecioBase(double precioBase) {
        this.precioBase = precioBase;
    }
    public void setNumeroHabitaciones(int numeroHabitaciones) {
        this.numeroHabitaciones = numeroHabitaciones;
    }
    public void setMetrosCuadrados(double metrosCuadrados) {
        this.metrosCuadrados = metrosCuadrados;
    }
    public void setCodigoPostal(String codigoPostal) {
        this.codigoPostal = codigoPostal;
    }

    public Anuncio(int numeroReferencia) {
        this.numeroReferencia = numeroReferencia;
    }

    public double getPrecioTotal() { 
        return precioBase + preciosGaraje.stream().mapToDouble(Double::doubleValue).sum();
    }

    @Override
    public int compareTo(Anuncio otro) {
        return Integer.compare(this.numeroReferencia, otro.numeroReferencia);
    }

    @Override
    public boolean equals(Object o) {
        if (this == o) return true;
        if (o == null || getClass() != o.getClass()) return false;
        Anuncio a = (Anuncio) o;

        return Double.compare(precioBase, a.precioBase) == 0
            && Objects.equals(preciosGaraje, a.preciosGaraje)
            && numeroHabitaciones == a.numeroHabitaciones
            && Double.compare(metrosCuadrados, a.metrosCuadrados) == 0
            && Objects.equals(codigoPostal, a.codigoPostal);
    }

    @Override
    public int hashCode() { 
        return Objects.hash(precioBase, preciosGaraje, numeroHabitaciones, metrosCuadrados, codigoPostal);
    }
}
