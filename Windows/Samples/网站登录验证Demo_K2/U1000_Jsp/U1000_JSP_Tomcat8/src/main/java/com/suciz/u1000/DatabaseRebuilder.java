package com.suciz.u1000;

import com.healthmarketscience.jackcess.*;
import java.io.File;
import java.util.*;

/** One-time utility which recreates the demo MDB without its unsupported text index. */
public final class DatabaseRebuilder {
    private DatabaseRebuilder() {}
    public static void main(String[] args) throws Exception {
        if(args.length!=2) throw new IllegalArgumentException("usage: input.mdb output.mdb");
        File input=new File(args[0]),output=new File(args[1]);
        if(output.exists()&&!output.delete()) throw new IllegalStateException("cannot replace "+output);
        List<Object[]> rows=new ArrayList<>();
        try(Database source=DatabaseBuilder.open(input)) {
            Table table=source.getTable("user_key"); List<? extends Column> columns=table.getColumns();
            for(Row row:table){Object[] values=new Object[6];for(int i=0;i<6;i++)values[i]=row.get(columns.get(i).getName());rows.add(values);}
        }
        try(Database target=DatabaseBuilder.create(Database.FileFormat.V2000,output)) {
            Table table=new TableBuilder("user_key")
                .addColumn(new ColumnBuilder("username",DataType.TEXT).setLength(255))
                .addColumn(new ColumnBuilder("password",DataType.TEXT).setLength(255))
                .addColumn(new ColumnBuilder("key1",DataType.LONG)).addColumn(new ColumnBuilder("key2",DataType.LONG))
                .addColumn(new ColumnBuilder("key3",DataType.LONG)).addColumn(new ColumnBuilder("key4",DataType.LONG)).toTable(target);
            for(Object[] row:rows)table.addRow(row);
        }
        System.out.println("Rebuilt "+output+" with "+rows.size()+" existing rows and no text index.");
    }
}
